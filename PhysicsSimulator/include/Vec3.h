#pragma once
#include <cmath>
#include <ostream>
#include <cassert>
#include "Math.h"

struct Vec3
{
	// values stored
	double x{};
	double y{};
	double z{};

	//default constructor
	constexpr Vec3() noexcept = default;

	//member constructor
	constexpr Vec3(double xVal, double yVal, double zVal) noexcept
		: x{ xVal }
		, y{ yVal }
		, z{ zVal }
	{ }

	//binary operators

	[[nodiscard]] constexpr friend Vec3 operator+(const Vec3& vec1, const Vec3& vec2) noexcept
	{
		return Vec3(vec1.x + vec2.x, vec1.y + vec2.y, vec1.z + vec2.z);
	}

	[[nodiscard]] constexpr friend Vec3 operator-(const Vec3& vec1, const Vec3& vec2) noexcept
	{
		return Vec3(vec1.x - vec2.x, vec1.y - vec2.y, vec1.z - vec2.z);
	}

	[[nodiscard]] constexpr friend Vec3 operator*(const Vec3& other, double scalar) noexcept
	{
		return Vec3(other.x * scalar, other.y * scalar, other.z * scalar);
	}

	[[nodiscard]] constexpr friend Vec3 operator*(double scalar, const Vec3& other) noexcept
	{
		return Vec3(other.x * scalar, other.y * scalar, other.z * scalar);
	}

	[[nodiscard]] constexpr friend Vec3 operator/(const Vec3& other, double scalar) noexcept
	{
		assert(!Math::equal(scalar, 0.0));

		return Vec3(other.x / scalar, other.y / scalar, other.z / scalar);
	}


	//compound assignment operators

	constexpr Vec3& operator+=(const Vec3& other) noexcept
	{
		x += other.x;
		y += other.y;
		z += other.z;
		return *this;
	}

	constexpr Vec3& operator-=(const Vec3& other) noexcept
	{
		x -= other.x;
		y -= other.y;
		z -= other.z;
		return *this;
	}

	constexpr Vec3& operator*=(double scalar) noexcept
	{
		x *= scalar;
		y *= scalar;
		z *= scalar;
		return *this;
	}

	constexpr Vec3& operator/=(double scalar) noexcept
	{
		assert(!Math::equal(scalar, 0.0));

		x /= scalar;
		y /= scalar;
		z /= scalar;
		return *this;
	}

	//unary negation operators

	[[nodiscard]] constexpr Vec3 operator-() const noexcept
	{
		return Vec3(-x, -y, -z);
	}

	//exact equality

	[[nodiscard]] constexpr bool operator==(const Vec3& other) const noexcept = default;

	//approximate equality

	[[nodiscard]] bool equals(const Vec3& other, double epsilon = 1e-9) const noexcept
	{
		return (Math::equal(x, other.x, epsilon) && Math::equal(y, other.y, epsilon) && Math::equal(z, other.z, epsilon));
	}

	//gets magnitude of vector

	[[nodiscard]] double magnitude() const noexcept
	{
		return std::sqrt((x * x) + (y * y) + (z * z));
	}

	//gets magnitude of vector squared

	[[nodiscard]] constexpr double magnitudeSquared() const noexcept
	{
		return ((x * x) + (y * y) + (z * z));
	}

	// makes the vector equal to 1 but keep direction

	[[nodiscard]] Vec3 normalised() const noexcept
	{
		double size{ magnitude() };

		if (Math::equal(size, 0.0))
		{
			return Vec3(0, 0, 0);
		}

		return Vec3(x / size, y / size, z / size);
	}

	//dot and cross multiplication

	[[nodiscard]] constexpr double dot(const Vec3& other) const noexcept
	{
		return (x * other.x) + (y * other.y) + (z * other.z);
	}

	[[nodiscard]] constexpr Vec3 cross(const Vec3& other) const noexcept
	{
		Vec3 answer{};

		answer.x = (y * other.z) - (z * other.y);
		answer.y = (z * other.x) - (x * other.z);
		answer.z = (x * other.y) - (y * other.x);

		return answer;
	}

	//rotation

	[[nodiscard]] Vec3 rotate(const Vec3& axis, double angleRadians) const noexcept
	{
		Vec3 k{ axis.normalised() };

		double cosTheta{ std::cos(angleRadians) };
		double sinTheta{ std::sin(angleRadians) };

		return (*this * cosTheta) + (k.cross(*this) * sinTheta) + (k * k.dot(*this) * (1.0 - cosTheta));
	}

	//debugging output

	friend std::ostream& operator<<(std::ostream& os, const Vec3& vec)
	{
		return os << '(' << vec.x << ", " << vec.y << ", " << vec.z << ')';
	}
};