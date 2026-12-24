#include <iostream>
#include <cmath>

bool equal(double a, double b, double epsilon = 1e-9)
{
	return std::fabs(a - b) <= epsilon;
}

struct Vec3
{
	double x{};
	double y{};
	double z{};

	constexpr Vec3() = default;

	constexpr Vec3(double xVal, double yVal, double zVal)
		: x{ xVal }
		, y{ yVal }
		, z{ zVal }
	{ }

	friend Vec3 operator+(const Vec3& vec1, const Vec3& vec2)
	{
		return Vec3(vec1.x + vec2.x, vec1.y + vec2.y, vec1.z + vec2.z);
	}

	friend Vec3 operator-(const Vec3& vec1, const Vec3& vec2)
	{
		return Vec3(vec1.x - vec2.x, vec1.y - vec2.y, vec1.z - vec2.z);
	}

	friend Vec3 operator*(const Vec3& other, double scalar)
	{
		return Vec3(other.x * scalar, other.y * scalar, other.z * scalar);
	}

	friend Vec3 operator*(double scalar, const Vec3& other)
	{
		return Vec3(other.x * scalar, other.y * scalar, other.z * scalar);
	}

	friend Vec3 operator/(const Vec3& other, double scalar)
	{
		return Vec3(other.x / scalar, other.y / scalar, other.z / scalar);
	}


	Vec3& operator+=(const Vec3& other)
	{
		x += other.x;
		y += other.y;
		z += other.z;
		return *this;
	}

	Vec3& operator-=(const Vec3& other)
	{
		x -= other.x;
		y -= other.y;
		z -= other.z;
		return *this;
	}

	Vec3& operator*=(double scalar)
	{
		x *= scalar;
		y *= scalar;
		z *= scalar;
		return *this;
	}

	Vec3& operator/=(double scalar)
	{
		x /= scalar;
		y /= scalar;
		z /= scalar;
		return *this;
	}

	double magnitude() const
	{
		return std::sqrt((x * x) + (y * y) + (z * z));
	}

	double magnitudeSquared() const
	{
		return ((x * x) + (y * y) + (z * z));
	}

	Vec3 normalised() const
	{
		double size{ magnitude() };

		if (size == 0)
		{
			return Vec3(0, 0, 0);
		}

		return Vec3(x / size, y / size, z / size);
	}

	double dot(const Vec3& other) const
	{
		return (x * other.x) + (y * other.y) + (z * other.z);
	}

	Vec3 cross(const Vec3& other) const
	{
		Vec3 answer{};

		answer.x = (y * other.z) - (z * other.y);
		answer.y = (z * other.x) - (x * other.z);
		answer.z = (x * other.y) - (y * other.x);

		return answer;
	}

	Vec3 rotate(const Vec3& axis, double angleRadians) const
	{
		Vec3 k{ axis.normalised() };

		double cosTheta{ std::cos(angleRadians) };
		double sinTheta{ std::sin(angleRadians) };

		return (*this * cosTheta) + (k.cross(*this) * sinTheta) + (k * k.dot(*this) * (1.0 - cosTheta));
	}
};



class RigidBody
{
private:

};

int main()
{
	const double g{ -9.81 };
	const double dt{ 0.001 };
	const double p{ 1.225 };

	double check{ 0.0 };
	double t{ 0.0 };

	double h{ 0.0 };
	double v{ 0.0 };
	double m{ 0.0 };
	double C_d{ 0.0 };
	double A{ 0.0 };

	std::cout << "Starting height: "; 
	std::cin >> h;

	std::cout << "Starting Velocity: ";
	std::cin >> v;

	std::cout << "Mass of Object: ";
	std::cin >> m;

	std::cout << "Drag Coefficient: ";
	std::cin >> C_d;

	std::cout << "Cross Sectional Area facing air: ";
	std::cin >> A;

	while (h > 0.0)
	{
		if (equal(check, 1.0))
		{
			std::cout << "Height: " << h << " Velocity: " << v << '\n';
			check = 0.0;
		}
		
		double F_g{ m * g };
		double F_d{ 0.5 * (p * (v * v) * C_d * A) };

		double F_net{ F_g + F_d };

		double a{ F_net / m };

		v = v + (a * dt);

		h = h + (v * dt);

		t += dt;
		check += dt;
	}

	std::cout << "Landed at: " << t << " seconds";

	return 0;
}