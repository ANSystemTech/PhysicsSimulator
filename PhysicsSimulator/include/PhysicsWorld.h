#pragma once
#include "Planet.h"
#include "PhysicsObject.h"
#include "Vec3.h"
#include <vector>

class PhysicsWorld
{
private:
	Planet planet;

	std::vector<PhysicsObject> objects{};

	double elapsedTime{ 0.0 };

	long long stepCount{ 0 };

public:

	explicit PhysicsWorld(const Planet& planetT) noexcept
		: planet{ planetT }
	{ }

	void addObject(const PhysicsObject& object);
	void step(double dt) noexcept;

	[[nodiscard]] const std::vector<PhysicsObject>& getObjects() const noexcept { return objects; }
	[[nodiscard]] const Planet& getPlanet() const noexcept { return planet; }
	[[nodiscard]] double getElapsedTime() const noexcept { return elapsedTime; }
};