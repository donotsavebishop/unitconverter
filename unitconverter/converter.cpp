// FILE: converter.cpp
// DESC: The math section

#include "converter.h"

std::vector<std::string> get_categories()
{
	return { "distance", "volume", "weight", "time", "temperature", "energy"};
}

std::vector<std::string> get_units(const std::string& measurement)
{
	if (measurement == "distance")
		return { "foot", "mile", "meter"};
	if (measurement == "volume")
		return { "teaspoon", "tablespoon", "fluid ounce", "cup", "pint", "quart", "gallon", "milliliter", "liter"};
	if (measurement == "weight")
		return { "pound", "kilogram"};
	if (measurement == "time")
		return { "second", "minute", "hour", "day", "week", "month", "year"};
	if (measurement == "temperature")
		return { "fahrenheit", "celsius", "kelvin"};
	if (measurement == "energy")
		return { "foot pound", "joule", "watt hour"};

	return {};
}

double convert_value(const std::string& measurement, const std::string& unit_a, const std::string& unit_b, double amount_a)
{
	double amount_b = 0.0;

	if (measurement == "distance")
	{
		std::map<std::string, double> distance_to_feet =
		{
			{ "foot", 1.0 },
			{ "mile", 5280.0 },
			{ "meter", 3.28084 }
		};

		double in_feet = amount_a * distance_to_feet[unit_a];
		amount_b = in_feet / distance_to_feet[unit_b];
	}

	if (measurement == "volume")
	{
		std::map<std::string, double> volume_to_teaspoons =
		{
			{ "teaspoon", 1.0 },
			{ "tablespoon", 3.0 },
			{ "fluid ounce", 6.0 },
			{ "cup", 48.0 },
			{ "pint", 96.0 },
			{ "quart", 192.0 },
			{ "gallon", 768.0 },
			{ "milliliter", 0.202884 },
			{ "liter", 202.884 },
		};

		double in_teaspoons = amount_a * volume_to_teaspoons[unit_a];
		amount_b = in_teaspoons / volume_to_teaspoons[unit_b];
	}

	if (measurement == "weight")
	{
		std::map<std::string, double> weight_to_pounds =
		{
			{ "pound", 1.0 },
			{ "kilogram", 2.20462 }
		};

		double in_pounds = amount_a * weight_to_pounds[unit_a];
		amount_b = in_pounds / weight_to_pounds[unit_b];
	}

	if (measurement == "time")
	{
		std::map<std::string, double> time_to_seconds =
		{
			{ "second", 1.0 },
			{ "minute", 60.0 },
			{ "hour", 3600 },
			{ "day", 86400 },
			{ "week", 604800 },
			{ "month", 2.628e+6 },
			{ "year", 3.154e+7 }
		};

		double in_seconds = amount_a * time_to_seconds[unit_a];
		amount_b = in_seconds / time_to_seconds[unit_b];
	}

	if (measurement == "temperature")
	{
		if (unit_a == "fahrenheit" && unit_b == "celsius") { amount_b = (5.0 / 9.0) * (amount_a - 32.0); }
		if (unit_a == "fahrenheit" && unit_b == "kelvin") { amount_b = (5.0 / 9.0) * (amount_a - 32.0) + 273.15; }

		if (unit_a == "celsius" && unit_b == "fahrenheit") { amount_b = (9.0 / 5.0) * (amount_a)+32.0; }
		if (unit_a == "celsius" && unit_b == "kelvin") { amount_b = amount_a + 273.15; }

		if (unit_a == "kelvin" && unit_b == "fahrenheit") { amount_b = (9.0 / 5.0) * (amount_a - 273.15) + 32.0; }
		if (unit_a == "kelvin" && unit_b == "celsius") { amount_b = amount_a - 273.15; }
	}

	if (measurement == "energy")
	{
		std::map<std::string, double> energy_to_joules =
		{
			{ "joule", 1.0 },
			{ "watt hour", 3600.0 },
			{ "foot pound", 1.35581795 }
		};

		double in_joules = amount_a * energy_to_joules[unit_a];
		amount_b = in_joules / energy_to_joules[unit_b];
	}

	return amount_b;
}