#include <iostream>
#include <cmath>

bool equal(double a, double b, double epsilon = 1e-9)
{
	return std::fabs(a - b) <= epsilon;
}

int main()
{
	const double gravity{ -9.81 };
	const double dt{ 0.01 };

	double check{ 0.0 };
	double time{ 0.0 };

	double position{ 0.0 };
	double velocity{ 0.0 };

	std::cout << "Starting height: "; 
	std::cin >> position;

	std::cout << "Starting Velocity: ";
	std::cin >> velocity;

	while (position > 0.0)
	{
		if (equal(check, 1.0))
		{
			std::cout << "Height: " << position << " Velocity: " << velocity << '\n';
			check = 0.0;
		}
		
		velocity += gravity * dt;

		position += velocity * dt;

		time += dt;
		check += dt;
	}

	std::cout << "Landed at: " << time << " seconds";

	return 0;
}