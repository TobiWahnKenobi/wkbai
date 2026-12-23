// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "ParticleContainer.h"
#include "ParticleSystem.h"
#include <cmath>

Vector3 Particle::getPosition(float time) {
	float dt = time - startTime;
	Vector3 pos = startPosition;
	pos += startVelocity * dt;
	for (auto& force : system->Particles.Forces) {
		if (force.direction == PSForceType::Gravity)
			pos.y += 0.5f * (force.intensity * (-9.81f)) * dt * dt;
	}
	return pos;
}

uint32_t Particle::getColor(float time)
{
	std::array<int, 4> colour;
	auto& colour_fn = system->Particles.Colour_Fn;
	if (colour_fn.isDynamic) {
		std::array<int, 4> a, b; float p;
		std::tie(a, b, p) = colour_fn.cdynamic.Gradient.getAtTime(time - startTime, { 255,255,255,255 });
		for (size_t i = 0; i < 4; i++)
			colour[i] = a[i] + (int)((float)(b[i] - a[i]) * p);
	}
	else {
		colour = colour_fn.cstatic.colour;
	}
	uint32_t packed = ((colour[0] & 255) << 24) | ((colour[1] & 255) << 16) | ((colour[2] & 255) << 8) | ((colour[3] & 255) << 0);
	return packed;
}

void ParticleContainer::generate(ParticleSystem* system, const Vector3& position, uint32_t objid, float prevTime, float nextTime) {
	float interval = system->Generation_Decision.Interval;
	// a standing fire's flames at its own moment of the interval, by its place and object (on the whole
	// second for all, every fire on the map let out its flames in the same frame, all in one pulse)
	float phase = 0.0f;
	if (system->standingFire) {
		uint32_t h = (uint32_t)std::lround(position.x * 2.0f) * 0x8da6b343u ^ (uint32_t)std::lround(position.z * 2.0f) * 0xd8163841u ^ objid * 0x9E3779B1u;
		h ^= h >> 15; h *= 0x2c1b3c6du; h ^= h >> 13;
		phase = (h & 0xffff) / 65536.0f * interval;
	}
	if (std::floor((prevTime + phase) / interval) < std::floor((nextTime + phase) / interval)) {
		// create the particle
		auto& partVector = particles[system];
		partVector.emplace_back();
		Particle& particle = partVector.back();
		particle.system = system;
		particle.startTime = nextTime;
		particle.startPosition = position;

		float maxAngle = system->State_Generation.Velocity.Direction.Cone * 3.141f / 180.0f;
		float angX = (((float)rand() / (float)RAND_MAX) * 2.0f - 1.0f) * maxAngle;
		float angY = (((float)rand() / (float)RAND_MAX) * 2.0f - 1.0f) * maxAngle;
		particle.startVelocity = Vector3(0,1,0).transformNormal(Matrix::getRotationXMatrix(angX)).transformNormal(Matrix::getRotationYMatrix(angY));
		auto& magRange = system->State_Generation.Velocity.Magnitude_Range;
		particle.startVelocity *= ((float)rand() / (float)RAND_MAX) * (magRange[1] - magRange[0]) + magRange[0];
		particle.objid = objid;

		auto& maxAgeRange = system->Particles.Max_Age_Range;
		particle.maxAge = ((float)rand() / (float)RAND_MAX) * (maxAgeRange[1] - maxAgeRange[0]) + maxAgeRange[0];
	}
}

void ParticleContainer::generateTrail(const Vector3& position, uint32_t objid, float prevTime, float nextTime)
{
	trails[objid].parts.push_back({ position, nextTime });
}

void ParticleContainer::update(float nextTime)
{
	for (auto& kv : particles) {
		auto& partVec = kv.second;
		for (size_t i = 0; i < partVec.size(); ++i) {
			if (nextTime - partVec[i].startTime >= partVec[i].maxAge) {
				partVec[i] = std::move(partVec.back());
				partVec.pop_back();
				--i;
			}
		}
	}

	for (auto next = trails.begin(); next != trails.end();) {
		auto it = next++;
		auto& trail = it->second;
		if (nextTime - trail.parts.back().startTime >= 2.0f) {
			trails.erase(it);
		}
	}
}
