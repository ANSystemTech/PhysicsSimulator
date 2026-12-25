#include "../include/PhysicsWorld.h"
#include "../include/Math.h"

void PhysicsWorld::addObject(const PhysicsObject& object)
{
	objects.push_back(object);
}

void PhysicsWorld::step(double dt) noexcept
{
	for (PhysicsObject& obj : objects)
	{
		double h{ obj.getPosition().y };

		if (h <= 0.0 && obj.getVelocity().y <= 0.0)
		{
			if (!Math::equal(h, 0.0))
			{
				obj.setPosition(Vec3{ obj.getPosition().x, 0.0, obj.getPosition().z });
				obj.zeroOut();
			}
			
			continue;
		}

		Vec3 gravityForce{ planet.getGravity(h) * obj.getMass() };
		obj.applyForce(gravityForce);

		Vec3 relativeVel{ obj.getVelocity() - planet.getWind(h) };
		double speedSq{ relativeVel.magnitudeSquared() };
		double rho{ planet.getAirDensity(h) };

		if (speedSq > 0.0)
		{
			double area{ obj.getEffectiveArea(relativeVel) };
			double dragMag{ 0.5 * rho * speedSq * obj.getDragCoefficient() * area };
			
			Vec3 dragForce{ -relativeVel.normalised() * dragMag };

			Vec3 centerOfPressureOffset{ obj.getOrientation() * 0.05 };
			obj.applyForceAtPoint(dragForce, centerOfPressureOffset);
		}

		Vec3 dampingTorque{ -obj.getAngularVelocity() * (0.02 * rho) };
		obj.applyTorque(dampingTorque);

		obj.integrate(dt);
	}

	++stepCount;
	elapsedTime = static_cast<double>(stepCount) * dt;
}