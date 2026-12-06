// wkbai - the spectator relay's crypto and helpers (RelayProtocol.h), with libsodium
// (https://libsodium.org, ISC licence: THIRD-PARTY-NOTICES.md)
// Licensed under the GNU General Public License 3

#include "RelayProtocol.h"
#include <sodium.h>

namespace Relay {

bool CryptoInit()
{
	static const int result = sodium_init();
	return result >= 0;
}

std::string RandomBytes(size_t n)
{
	std::string s(n, '\0');
	if (n)
		randombytes_buf(s.data(), n);
	return s;
}

std::string Hex(const std::string& bytes)
{
	static const char* const digits = "0123456789abcdef";
	std::string s;
	s.reserve(bytes.size() * 2);
	for (unsigned char c : bytes) {
		s.push_back(digits[c >> 4]);
		s.push_back(digits[c & 15]);
	}
	return s;
}

std::string FromHex(const std::string& hex)
{
	auto value = [](char c) -> int {
		if (c >= '0' && c <= '9') return c - '0';
		if (c >= 'a' && c <= 'f') return c - 'a' + 10;
		if (c >= 'A' && c <= 'F') return c - 'A' + 10;
		return -1;
	};
	if (hex.size() % 2)
		return std::string();
	std::string s;
	for (size_t i = 0; i < hex.size(); i += 2) {
		const int a = value(hex[i]), b = value(hex[i + 1]);
		if (a < 0 || b < 0)
			return std::string();
		s.push_back((char)(a * 16 + b));
	}
	return s;
}

std::string PasswordVerifier(const std::string& password, const std::string& salt)
{
	if (!CryptoInit() || salt.size() != crypto_pwhash_SALTBYTES)
		return std::string();
	std::string out(VERIFIER_BYTES, '\0');
	if (crypto_pwhash((unsigned char*)out.data(), out.size(), password.data(), password.size(), (const unsigned char*)salt.data(),
		crypto_pwhash_OPSLIMIT_INTERACTIVE, crypto_pwhash_MEMLIMIT_INTERACTIVE, crypto_pwhash_ALG_ARGON2ID13) != 0)
		return std::string();
	return out;
}

std::string PasswordProof(const std::string& verifier, const std::string& nonce, const std::string& game)
{
	if (!CryptoInit() || verifier.size() < crypto_generichash_KEYBYTES_MIN)
		return std::string();
	const std::string message = "wkbai-spectator\n" + nonce + "\n" + game;
	std::string out(PROOF_BYTES, '\0');
	crypto_generichash((unsigned char*)out.data(), out.size(), (const unsigned char*)message.data(), message.size(),
		(const unsigned char*)verifier.data(), verifier.size());
	return out;
}

std::string KeyProof(const std::string& relayKey, const std::string& nonce)
{
	if (!CryptoInit())
		return std::string();
	unsigned char key[32];
	const std::string keyText = "wkbai-relay-key\n" + relayKey;
	crypto_generichash(key, sizeof(key), (const unsigned char*)keyText.data(), keyText.size(), nullptr, 0);
	const std::string message = "wkbai-relay-host\n" + nonce;
	std::string out(PROOF_BYTES, '\0');
	crypto_generichash((unsigned char*)out.data(), out.size(), (const unsigned char*)message.data(), message.size(), key, sizeof(key));
	sodium_memzero(key, sizeof(key));
	return out;
}

bool SameBytes(const std::string& a, const std::string& b)
{
	if (a.size() != b.size() || a.empty())
		return false;
	return sodium_memcmp(a.data(), b.data(), a.size()) == 0;
}

bool HostKeyPair(std::string& publicKey, std::string& secretKey)
{
	if (!CryptoInit())
		return false;
	publicKey.assign(crypto_sign_PUBLICKEYBYTES, '\0');
	secretKey.assign(crypto_sign_SECRETKEYBYTES, '\0');
	return crypto_sign_keypair((unsigned char*)publicKey.data(), (unsigned char*)secretKey.data()) == 0;
}

std::string HostKeyFingerprint(const std::string& publicKey)
{
	if (!CryptoInit() || publicKey.size() != HOST_KEY_BYTES)
		return std::string();
	static const char context[] = "wkbai-host-key";
	unsigned char out[crypto_generichash_BYTES];
	crypto_generichash(out, sizeof(out), (const unsigned char*)publicKey.data(), publicKey.size(), (const unsigned char*)context, sizeof(context) - 1);
	return Hex(std::string((const char*)out, FINGERPRINT_BYTES));
}

std::string HashesMessage(uint32_t from, uint32_t to, uint32_t every, bool (*hashOf)(void* context, uint32_t step, uint64_t& hash), void* context)
{
	if (!CryptoInit() || every == 0 || to < from || (to - from) % every)
		return std::string();
	crypto_generichash_state state;
	crypto_generichash_init(&state, nullptr, 0, 32);
	for (uint64_t step = from; step <= to; step += every) {
		uint64_t hash = 0;
		if (!hashOf(context, (uint32_t)step, hash))
			return std::string();
		std::string item;
		PutU32(item, (uint32_t)step);
		PutU64(item, hash);
		crypto_generichash_update(&state, (const unsigned char*)item.data(), item.size());
	}
	unsigned char digest[32];
	crypto_generichash_final(&state, digest, sizeof(digest));
	std::string message = "wkbai-host-hashes\n";
	PutU32(message, from);
	PutU32(message, to);
	PutU32(message, every);
	message.append((const char*)digest, sizeof(digest));
	return message;
}

std::string HostSign(const std::string& secretKey, const std::string& message)
{
	if (!CryptoInit() || secretKey.size() != crypto_sign_SECRETKEYBYTES)
		return std::string();
	std::string signature(crypto_sign_BYTES, '\0');
	crypto_sign_detached((unsigned char*)signature.data(), nullptr, (const unsigned char*)message.data(), message.size(), (const unsigned char*)secretKey.data());
	return signature;
}

bool HostVerify(const std::string& publicKey, const std::string& message, const std::string& signature)
{
	if (!CryptoInit() || publicKey.size() != crypto_sign_PUBLICKEYBYTES || signature.size() != crypto_sign_BYTES || message.empty())
		return false;
	return crypto_sign_verify_detached((const unsigned char*)signature.data(), (const unsigned char*)message.data(), message.size(), (const unsigned char*)publicKey.data()) == 0;
}

bool TurnAt(const std::string& data, size_t at, uint32_t& step, size_t& length)
{
	if (at + 6 > data.size())
		return false;
	step = GetU32(data, at);
	const uint32_t count = (uint8_t)data[at + 4] | ((uint32_t)(uint8_t)data[at + 5] << 8);
	size_t p = at + 6;
	for (uint32_t i = 0; i < count; i++) {
		if (p + 3 > data.size())
			return false;
		const uint32_t n = (uint8_t)data[p + 1] | ((uint32_t)(uint8_t)data[p + 2] << 8);
		p += 3 + n;
		if (p > data.size())
			return false;
	}
	length = p - at;
	return true;
}

} // namespace Relay
