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

	Vec3 operator+(const Vec3& other) const
	{
		return Vec3(x + other.x, y + other.y, z + other.z);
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