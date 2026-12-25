#include "../include/PhysicsObject.h"
#include <cassert>
#include <algorithm>
#include <cmath>

void PhysicsObject::applyForce(const Vec3& force) noexcept
{
	forceAccumulator += force;
}

void PhysicsObject::applyTorque(const Vec3& torque) noexcept
{
	torqueAccumulator += torque;
}

void PhysicsObject::applyForceAtPoint(const Vec3& force, const Vec3& offsetFromCenter) noexcept
{
	applyForce(force);
	applyTorque(offsetFromCenter.cross(force));
}

double PhysicsObject::getEffectiveArea(const Vec3& airDirection) const noexcept
{
	return baseArea * std::max(0.05, std::abs((orientation.dot(airDirection.normalised()))));
}

void PhysicsObject::integrate(double dt) noexcept
{
	assert(dt > 0.0);

	velocity += (forceAccumulator / mass) * dt;
	position += velocity * dt;

	angularVelocity += (torqueAccumulator / momentOfInertia) * dt;

	double spinSpeed{ angularVelocity.magnitude() };

	if (spinSpeed > 0.0)
	{
		orientation = orientation.rotate(angularVelocity, spinSpeed * dt).normalised();
	}

	forceAccumulator = Vec3{};
	torqueAccumulator = Vec3{};
}

void PhysicsObject::zeroOut()noexcept
{
	velocity = Vec3{};
	forceAccumulator = Vec3{};
	angularVelocity = Vec3{};
	torqueAccumulator = Vec3{};
}