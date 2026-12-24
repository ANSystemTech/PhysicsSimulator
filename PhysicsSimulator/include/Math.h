#pragma once
#include <cmath>

namespace Math
{
	[[nodiscard]] inline constexpr bool equal(double a, double b, double epsilon = 1e-9) noexcept
	{
		return std::fabs(a - b) <= epsilon;
	}
}