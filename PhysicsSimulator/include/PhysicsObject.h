#pragma once
#include "Vec3.h"
#include <cassert>

class PhysicsObject
{
private:
	//linear state

	Vec3 position{};
	Vec3 velocity{};

	Vec3 forceAccumulator{};

	double mass{ 1.0 };

	//angular state

	Vec3 orientation{ 0.0, 1.0, 0.0 };

	Vec3 angularVelocity{};

	Vec3 torqueAccumulator{};

	double momentOfInertia{ 1.0 };

	double dragCoefficient{ 0.47 };
	double baseArea{ 1.0 };

public:

	PhysicsObject() noexcept =  default;

	PhysicsObject(double massT, double momentOfInertiaT, double dragCoefficientT, double baseAreaT) noexcept
		: mass{ massT }
		, momentOfInertia{ momentOfInertiaT }
		, dragCoefficient{ dragCoefficientT }
		, baseArea{ baseAreaT }
	{
		assert(mass > 0.0 && momentOfInertia > 0.0);
	}

	PhysicsObject
	(
		const Vec3& positionT, const Vec3& velocityT, double massT, 
		const Vec3& orientationT, const Vec3& angularVelocityT, double momentOfInertiaT,
		double dragCoefficientT, double baseAreaT
	) noexcept
		: position{ positionT }
		, velocity{ velocityT }
		, mass{ massT }
		, orientation{ orientationT.normalised() }
		, angularVelocity{ angularVelocityT }
		, momentOfInertia{ momentOfInertiaT }
		, dragCoefficient{ dragCoefficientT }
		, baseArea{ baseAreaT }
	{
		assert(mass > 0.0 && momentOfInertia > 0.0);
	}

	[[nodiscard]] const Vec3& getPosition() const noexcept { return position; }
	[[nodiscard]] const Vec3& getVelocity() const noexcept { return velocity; }
	[[nodiscard]] const Vec3& getOrientation() const noexcept { return orientation; }
	[[nodiscard]] const Vec3& getAngularVelocity() const noexcept { return angularVelocity; }
	[[nodiscard]] double getMass() const noexcept { return mass; }
	[[nodiscard]] double getMomentOfInertia() const noexcept { return momentOfInertia; }
	[[nodiscard]] double getDragCoefficient() const noexcept { return dragCoefficient; }
	[[nodiscard]] double getBaseArea() const noexcept { return baseArea; }

	void setPosition(const Vec3& newPosition) { position = newPosition; }
	void setVelocity(const Vec3& newVelocity) { velocity = newVelocity; }

	void applyForce(const Vec3& force) noexcept;
	void applyTorque(const Vec3& torque) noexcept;
	void applyForceAtPoint(const Vec3& force, const Vec3& offsetFromCenter) noexcept;
	[[nodiscard]] double getEffectiveArea(const Vec3& airDirection) const noexcept;
	void integrate(double dt) noexcept;
	void zeroOut() noexcept;
};