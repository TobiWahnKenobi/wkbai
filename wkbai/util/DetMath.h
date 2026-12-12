// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

#include <cmath>
#include <cstdint>
#include <limits>
#include <type_traits>

// The simulation's transcendental functions, the same to the last bit on every platform.
//
// Lockstep peers run the same simulation from the same commands, so every number in it must
// come out the same on Windows (MSVC), Linux (glibc) and macOS / iOS (Apple's libm). The basic
// operations (+ - * /), sqrt, floor and ldexp are exactly rounded by IEEE 754 and so the same
// everywhere; sin, cos, atan2, exp, log and pow are not: each C library has its own, and they
// can differ in the last bit. Those here are built from the exact operations only (a range
// reduction and a polynomial, in double), so they give the same result wherever they run,
// within about 1e-15 of the true value: after the conversion to float the same as std:: nearly
// always. The build turns off the contraction of a * b + c into one fused operation
// (-ffp-contract=off; MSVC's /fp:precise doesn't contract), which would round differently.
//
// The simulation (server, orders, movement, formations, the AI, the scripts' values) uses
// these; drawing, sound and the interface keep std::.
namespace dm {

constexpr double PI = 3.14159265358979323846;
constexpr double PI_2 = 1.57079632679489661923;

namespace detail {
	// pi/2 in two parts (fdlibm's): the first's 33 bits times any k under 2^20 are exact
	constexpr double PIO2_HI = 1.57079632673412561417e+00;
	constexpr double PIO2_LO = 6.07710050650619224932e-11;
	constexpr double LN2_HI = 6.93147180369123816490e-01;
	constexpr double LN2_LO = 1.90821492927058770002e-10;
	constexpr double INV_LN2 = 1.44269504088896338700e+00;

	// x = k pi/2 + r, |r| <= pi/4 (a little more for large x); k's lowest two bits
	inline double reducePio2(double x, int& quadrant)
	{
		const double k = std::floor(x * 0.636619772367581343076 + 0.5);
		// k mod 4 without converting k to an integer: past int64's range that conversion differs
		// between x86 and ARM (k is a whole number, so every step here is exact)
		quadrant = (int)(k - 4.0 * std::floor(k * 0.25));
		return (x - k * PIO2_HI) - k * PIO2_LO;
	}
	// sin and cos on [-pi/4, pi/4]: their Taylor series to the 17th / 18th power (the next term
	// is under 1e-17 there)
	inline double sinPoly(double r)
	{
		const double z = r * r;
		return r * (1.0 + z * (-1.0 / 6 + z * (1.0 / 120 + z * (-1.0 / 5040 + z * (1.0 / 362880 + z * (-1.0 / 39916800
			+ z * (1.0 / 6227020800.0 + z * (-1.0 / 1307674368000.0 + z * (1.0 / 355687428096000.0)))))))));
	}
	inline double cosPoly(double r)
	{
		const double z = r * r;
		return 1.0 + z * (-1.0 / 2 + z * (1.0 / 24 + z * (-1.0 / 720 + z * (1.0 / 40320 + z * (-1.0 / 3628800
			+ z * (1.0 / 479001600.0 + z * (-1.0 / 87178291200.0 + z * (1.0 / 20922789888000.0 + z * (-1.0 / 6402373705728000.0)))))))));
	}
	// atan on [0, tan(pi/12)]: its series to the 27th power (the next term under 1e-17)
	inline double atanPoly(double x)
	{
		const double z = x * x;
		double s = 1.0 / 27;
		for (int n = 25; n >= 1; n -= 2)
			s = 1.0 / n - z * s;
		return x * s;
	}
	// atan for x >= 0
	inline double atanPositive(double x)
	{
		constexpr double TAN_PI_12 = 0.267949192431122706473; // 2 - sqrt(3)
		constexpr double SQRT3 = 1.73205080756887729353;
		bool inverted = false;
		if (x > 1.0) {
			x = 1.0 / x;
			inverted = true;
		}
		double r;
		if (x > TAN_PI_12)
			r = PI / 6 + atanPoly((x * SQRT3 - 1.0) / (x + SQRT3));
		else
			r = atanPoly(x);
		return inverted ? PI_2 - r : r;
	}
}

inline double sin(double x)
{
	if (!std::isfinite(x))
		return std::numeric_limits<double>::quiet_NaN();
	int q;
	const double r = detail::reducePio2(x, q);
	switch (q) {
	case 0: return detail::sinPoly(r);
	case 1: return detail::cosPoly(r);
	case 2: return -detail::sinPoly(r);
	default: return -detail::cosPoly(r);
	}
}
inline double cos(double x)
{
	if (!std::isfinite(x))
		return std::numeric_limits<double>::quiet_NaN();
	int q;
	const double r = detail::reducePio2(x, q);
	switch (q) {
	case 0: return detail::cosPoly(r);
	case 1: return -detail::sinPoly(r);
	case 2: return -detail::cosPoly(r);
	default: return detail::sinPoly(r);
	}
}
inline double tan(double x)
{
	return sin(x) / cos(x);
}
inline double atan(double x)
{
	if (std::isnan(x))
		return x;
	return x < 0.0 ? -detail::atanPositive(-x) : detail::atanPositive(x);
}
// atan2 as the C library's: the angle of (x, y) in [-pi, pi], the signs of zeros respected
inline double atan2(double y, double x)
{
	if (std::isnan(x) || std::isnan(y))
		return std::numeric_limits<double>::quiet_NaN();
	if (x == 0.0 && y == 0.0)
		return std::signbit(x) ? (std::signbit(y) ? -PI : PI) : (std::signbit(y) ? -0.0 : 0.0);
	if (std::isinf(x) || std::isinf(y)) {
		const double ax = std::isinf(x) ? (x > 0 ? PI / 4 : 3 * PI / 4) : 0.0;
		double a = std::isinf(y) ? (std::isinf(x) ? ax : PI_2) : (x > 0 ? 0.0 : PI);
		return std::signbit(y) ? -a : a;
	}
	const double ay = std::fabs(y), ax = std::fabs(x);
	// the angle of (|x|, |y|) in [0, pi/2]: from the smaller ratio, so it never overflows
	double a = ay <= ax ? detail::atanPositive(ay / ax) : PI_2 - detail::atanPositive(ax / ay);
	if (std::signbit(x))
		a = PI - a;
	return std::signbit(y) ? -a : a;
}
inline double asin(double x)
{
	if (!(x >= -1.0 && x <= 1.0))
		return std::numeric_limits<double>::quiet_NaN();
	return atan2(x, std::sqrt((1.0 - x) * (1.0 + x)));
}
inline double acos(double x)
{
	if (!(x >= -1.0 && x <= 1.0))
		return std::numeric_limits<double>::quiet_NaN();
	return atan2(std::sqrt((1.0 - x) * (1.0 + x)), x);
}
inline double exp(double x)
{
	if (std::isnan(x))
		return x;
	if (x > 709.7)
		return std::numeric_limits<double>::infinity();
	if (x < -745.2)
		return 0.0;
	// x = k ln2 + r, |r| <= ln2 / 2: e^r by its series to the 14th power (the next term under 1e-17)
	const double k = std::floor(x * detail::INV_LN2 + 0.5);
	const double r = (x - k * detail::LN2_HI) - k * detail::LN2_LO;
	double s = 1.0;
	for (int n = 14; n >= 1; n--)
		s = 1.0 + s * r / n;
	return std::ldexp(s, (int)k);
}
inline double log(double x)
{
	if (std::isnan(x) || x < 0.0)
		return std::numeric_limits<double>::quiet_NaN();
	if (x == 0.0)
		return -std::numeric_limits<double>::infinity();
	if (std::isinf(x))
		return x;
	// x = m 2^e, m in [sqrt(1/2), sqrt(2)); log m = 2 atanh(s), s = (m - 1) / (m + 1), |s| < 0.172
	int e;
	double m = std::frexp(x, &e);
	if (m < 0.70710678118654752440) {
		m *= 2.0;
		e--;
	}
	const double s = (m - 1.0) / (m + 1.0), z = s * s;
	double t = 1.0 / 23;
	for (int n = 21; n >= 1; n -= 2)
		t = 1.0 / n + z * t;
	return (e * detail::LN2_HI + 2.0 * s * t) + e * detail::LN2_LO;
}
inline double pow(double a, double b)
{
	if (b == 0.0)
		return 1.0;
	if (std::isnan(a) || std::isnan(b))
		return std::numeric_limits<double>::quiet_NaN();
	if (a == 0.0)
		return b > 0.0 ? 0.0 : std::numeric_limits<double>::infinity();
	if (a < 0.0) {
		// only for a whole power, its sign by the power's parity
		if (std::floor(b) != b)
			return std::numeric_limits<double>::quiet_NaN();
		const double r = exp(b * log(-a));
		return std::fmod(b, 2.0) != 0.0 ? -r : r;
	}
	return exp(b * log(a));
}
inline double hypot(double x, double y)
{
	return std::sqrt(x * x + y * y);
}

// in float as the simulation uses them (computed in double, rounded once)
inline float sin(float x) { return (float)sin((double)x); }
inline float cos(float x) { return (float)cos((double)x); }
inline float tan(float x) { return (float)tan((double)x); }
inline float atan(float x) { return (float)atan((double)x); }
inline float atan2(float y, float x) { return (float)atan2((double)y, (double)x); }
inline float asin(float x) { return (float)asin((double)x); }
inline float acos(float x) { return (float)acos((double)x); }
inline float exp(float x) { return (float)exp((double)x); }
inline float log(float x) { return (float)log((double)x); }
inline float pow(float a, float b) { return (float)pow((double)a, (double)b); }
inline float hypot(float x, float y) { return (float)hypot((double)x, (double)y); }

// mixed or whole arguments in double, as std:: promotes them
namespace detail {
	template <typename A, typename B> constexpr bool mixed = std::is_arithmetic_v<A> && std::is_arithmetic_v<B>
		&& !(std::is_same_v<A, B> && std::is_floating_point_v<A>);
}
template <typename A, typename B, typename = std::enable_if_t<detail::mixed<A, B>>> inline double pow(A a, B b) { return pow((double)a, (double)b); }
template <typename A, typename B, typename = std::enable_if_t<detail::mixed<A, B>>> inline double atan2(A y, B x) { return atan2((double)y, (double)x); }
template <typename A, typename B, typename = std::enable_if_t<detail::mixed<A, B>>> inline double hypot(A x, B y) { return hypot((double)x, (double)y); }
#define WKB_DM_WHOLE(f) template <typename T, typename = std::enable_if_t<std::is_integral_v<T>>> inline double f(T x) { return f((double)x); }
WKB_DM_WHOLE(sin) WKB_DM_WHOLE(cos) WKB_DM_WHOLE(tan) WKB_DM_WHOLE(atan) WKB_DM_WHOLE(asin) WKB_DM_WHOLE(acos) WKB_DM_WHOLE(exp) WKB_DM_WHOLE(log)
#undef WKB_DM_WHOLE

// A float to a whole number as x64 Windows converts it, on every processor. C++ leaves a value
// outside the target's range (or NaN) undefined, and the processors differ: x86 gives int's
// minimum, ARM saturates to the nearest limit and makes NaN 0. A script's value (a count, an
// index, an item) can be anything, so the simulation converts those with these.
inline int toInt(double x)
{
	return x > -2147483649.0 && x < 2147483648.0 ? (int)x : std::numeric_limits<int>::min();
}
// as MSVC's (size_t)x: through int64 (a negative value wraps around), 2^63 outside that and
// for NaN
inline uint64_t toSize(double x)
{
	if (x >= -9223372036854775808.0 && x < 9223372036854775808.0)
		return (uint64_t)(int64_t)x;
	if (x >= 9223372036854775808.0 && x < 18446744073709551616.0)
		return (uint64_t)x;
	return (uint64_t)1 << 63;
}
// as MSVC's (uint32_t)x: through int64 and its lowest 32 bits (a negative value or one past
// 2^32 wraps around), 0 outside int64's range and for NaN
inline uint32_t toU32(double x)
{
	return x >= -9223372036854775808.0 && x < 9223372036854775808.0 ? (uint32_t)(uint64_t)(int64_t)x : 0;
}

} // namespace dm
