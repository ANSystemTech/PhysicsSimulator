#pragma once
#include "PhysicsWorld.h"
#include "Vec3.h"
#include <iostream>
#include <string>
#include <stdexcept>
#include <type_traits>
#include <vector>
#include <numbers>

class App
{
private:
	double dt{ 0.001 };

	double printInterval{ 1.0 };

	Planet selection{ Planet::createEarth() };

	template <typename T>
	void getInput(T& value, const std::string& message, T minValidValue, T maxValidValue)
	{
		std::string input{};

		while (true)
		{
			std::cout << message;
			std::getline(std::cin, input);

			try
			{
				std::size_t pos{ 0 };
				
				if constexpr (std::is_same_v<T, int>)
				{
					value = std::stoi(input, &pos);
				}
				else if constexpr (std::is_same_v<T, long>)
				{
					value = std::stol(input, &pos);
				}
				else if constexpr (std::is_same_v<T, long long>)
				{
					value = std::stoll(input, &pos);
				}
				else if constexpr (std::is_same_v<T, double>)
				{
					value = std::stod(input, &pos);
				}

				if (pos != input.length())
				{
					throw std::invalid_argument("Invalid characters detected");
				}

				if (value < minValidValue || value > maxValidValue)
				{
					throw std::out_of_range("Choice out of range");
				}

				break;
			}
			catch (const std::invalid_argument&)
			{
				std::cout << "Invalid input.\n";
			}
			catch (const std::out_of_range&)
			{
				std::cout << "Invalid input.\n";
			}
		}
	}

	Planet getPlanetFromUser()
	{
		
		int userChoice{};

		getInput(userChoice, "Select a preset 1. Earth 2. Custom : ", 1, 2);
		
		if (userChoice == 1)
		{
			double x{}, y{}, z{};

			getInput(x, "Input Wind Speed X velocity: ", -1000.0, 1000.0);
			getInput(y, "Input Wind Speed Y velocity: ", -1000.0, 1000.0);
			getInput(z, "Input Wind Speed Z velocity: ", -1000.0, 1000.0);

			Vec3 wind{ x, y, z };

			return Planet::createEarth(wind);
		}
		else
		{
			double surfaceGravity{};
			double radius{};
			double gasConstant{};
			double maxAtmosphericAltitude{};

			int layersAmount{};

			std::vector<AtmosphericLayer> layers{};

			getInput(surfaceGravity, "Input planet gravity: ", 0.0, 250.0);
			getInput(radius, "Input planet radius: ", 1000.0, 699110000.0);
			getInput(gasConstant, "Input specific gas constant: ", 0.1, 10000.0);
			getInput(maxAtmosphericAltitude, "Input maximum atmospheric altitude: ", 0.0, 1000000.0);

			double x{}, y{}, z{};

			getInput(x, "Input Wind Speed X velocity: ", -1000.0, 1000.0);
			getInput(y, "Input Wind Speed Y velocity: ", -1000.0, 1000.0);
			getInput(z, "Input Wind Speed Z velocity: ", -1000.0, 1000.0);

			Vec3 wind{ x, y, z };

			getInput(layersAmount, "Input amount of atmospheric layers: ", 0, 20);

			for (int i{ 1 }; i <= layersAmount; ++i)
			{
				double baseAltitude{};
				double baseTemperature{};
				double lapseRate{};
				double basePressure{};

				double prevMinAlt{ 0.0 };

				if (i != 1)
				{
					prevMinAlt = layers[i - 2].baseAltitude;
				}

				getInput(baseAltitude, std::string("Input starting altitude of layer ") + std::to_string(i) + " : ", prevMinAlt, 2500000.0);
				getInput(baseTemperature, std::string("Input temperature of layer ") + std::to_string(i) + " : ", 0.1, 25000.0);
				getInput(lapseRate, std::string("Input lapse rate of layer ") + std::to_string(i) + " : ", -25000.0, 25000.0);
				getInput(basePressure, std::string("Input pressure of layer ") + std::to_string(i) + " : ", 0.0, 2500000.0);

				layers.push_back({ baseAltitude, baseTemperature, lapseRate, basePressure });
			}

			return Planet{ surfaceGravity, radius, gasConstant, maxAtmosphericAltitude, wind, layers, layersAmount };
		}
	}

	PhysicsObject getObject()
	{
		std::string message{ "Select an object  1. Solid sphere  2. Flat plane  3. Solid cylinder  4. Cube  5. Custom: " };
		int choice{};

		getInput(choice, message, 1, 5);

		if (choice == 1)
		{
			double mass{};
			double radius{};

			
		}
	}

public:

	App() = default;

	void run()
	{
		selection = getPlanetFromUser();


	}
};