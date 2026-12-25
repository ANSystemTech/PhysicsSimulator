#include "../include/Planet.h"
#include <array>
#include <algorithm>
#include <cmath>
#include "../include/Math.h"

Planet Planet::createEarth(const Vec3& surfaceWind) noexcept
{
	const std::vector<AtmosphericLayer> layers
	{ 
		{ 0.0, 288.15, -0.0065, 101325.00 },
		{ 11000.0, 216.65, 0.0000, 22632.06 },
		{ 20000.0, 216.65, 0.0010, 5474.89 },
		{ 32000.0, 228.65, 0.0028, 868.02 },
		{ 47000.0, 270.65, 0.0000, 110.91 },
		{ 51000.0, 270.65, -0.0028, 66.94 },
		{ 71000.0, 214.65, -0.0020, 3.96 }
	} ;

	return Planet(9.80665, 6371000.0, 287.05287, 86000.0, surfaceWind, layers, 7);
}

const AtmosphericLayer& Planet::getLayerAt(double altitude) const noexcept
{
	double h{ std::max(0.0, altitude) };

	for (std::size_t i{ layers.size() - 1 }; i > 0; --i)
	{
		if (h >= layers[i].baseAltitude)
		{
			return layers[i];
		}
	}

	return layers[0];
}

Vec3 Planet::getGravity(double altitude) const noexcept
{
	double h{ std::max(0.0, altitude) };

	double ratio{ radius / (radius + h) };

	return Vec3(0.0, -surfaceGravity * ratio * ratio, 0.0);
}

double Planet::getTemperature(double altitude) const noexcept
{
	double h{ std::min(altitude, maxAtmosphericAltitude) };

	h = std::max(0.0, h);

	const AtmosphericLayer& layer{ getLayerAt(h) };

	return layer.baseTemperature + layer.lapseRate * (h - layer.baseAltitude);
}

double Planet::getPressure(double altitude) const noexcept
{
	if (altitude >= maxAtmosphericAltitude)
	{
		return 0.0;
	}

	if (layersAmount == 0)
	{
		return 0.0;
	}

	double h{ std::max(0.0, altitude) };
	
	const AtmosphericLayer& layer{ getLayerAt(h) };

	if (Math::equal(layer.lapseRate, 0.0))
	{
		return layer.basePressure * std::exp((-surfaceGravity * (h - layer.baseAltitude)) / (gasConstant * layer.baseTemperature));
	}
	
	double temp{ layer.baseTemperature + layer.lapseRate * (h - layer.baseAltitude) };

	double exponent{ -surfaceGravity / (gasConstant * layer.lapseRate) };

	return layer.basePressure * std::pow(temp / layer.baseTemperature, exponent);
}

double Planet::getAirDensity(double altitude) const noexcept
{
	if (altitude >= maxAtmosphericAltitude)
	{
		return 0.0;
	}

	double temp{ getTemperature(altitude) };
	double pressure{ getPressure(altitude) };
	
	return pressure / (gasConstant * temp);
}

Vec3 Planet::getWind(double altitude) const noexcept
{
	if (altitude >= maxAtmosphericAltitude || baseWind.equals(Vec3{}))
	{
		return Vec3{};
	}

	double h{ std::max(0.0, altitude) };

	double boundaryFactor{ std::max(0.2, std::pow(std::min(h, 1000.0) / 1000.0, 0.15)) };

	double distFromJet{ h - 11000.0 };
	double jetBoost{ 2.5 * std::exp(-(distFromJet * distFromJet) / (2.0 * 3500.0 * 3500.0)) };

	double altitudeTaper{ std::max(0.05, 1.0 - (h / maxAtmosphericAltitude)) };

	double totalMultiplier{ std::max(0.05, (boundaryFactor + jetBoost) * altitudeTaper) };

	return baseWind * totalMultiplier;
}