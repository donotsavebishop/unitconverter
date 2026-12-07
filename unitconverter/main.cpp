// NAME: unitconverter v0.2.3
// DATE: 20261206
// FILE: main.cpp
// DESC: Converts a selection of units in both directions.
// TODO:
// v0.2.3: Clarity/preparation update (evaluator and output unnecessary for graphical interface, only math portion changed)
// v1.0.0: Graphical functionality

#include <iostream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <map>

int main()
{
	// Section: Evaluator (planned removal in v1.0.0)
	std::vector<std::string> list_measurements = {"distance", "volume", "weight", "time", "temperature", "energy"};
	std::string measurement;

	std::cout << "[ distance | volume | weight | time | temperature | energy ]\n";

	while (true)
		if (std::find(list_measurements.begin(), list_measurements.end(), measurement) != list_measurements.end())
		{
			break;
		}
		else
		{
			std::cout << "MEASURE: ";
			std::getline(std::cin, measurement);
		}
	
	std::string unit_a;
	std::string unit_b;

	if (measurement == "distance")
	{
		std::vector<std::string> list_distance_units = {"foot", "mile", "meter"};

		std::cout << "[ foot | mile | meter ]\n";

		while (true)
			if (std::find(list_distance_units.begin(), list_distance_units.end(), unit_a) != list_distance_units.end())
			{
				break;
			}
			else
			{
				std::cout << "UNIT A: ";
				std::getline(std::cin, unit_a);
			}

		std::cout << "[ foot | mile | meter ]\n";

		while (true)
			if (std::find(list_distance_units.begin(), list_distance_units.end(), unit_b) != list_distance_units.end())
			{
				break;
			}
			else
			{
				std::cout << "UNIT B: ";
				std::getline(std::cin, unit_b);
			}
	}

	if (measurement == "volume")
	{
		std::vector<std::string> list_volume_units = {"gallon", "quart", "pint", "cup", "fluid ounce", "tablespoon", "teaspoon", "liter", "milliliter"};
		std::cout << "[ gallon | quart | pint | cup | fluid ounce | tablespoon | teaspoon | liter | milliliter ]\n";
		while (true)
			if (std::find(list_volume_units.begin(), list_volume_units.end(), unit_a) != list_volume_units.end())
			{
				break;
			}
			else
			{
				std::cout << "UNIT A: ";
				std::getline(std::cin, unit_a);
			}

		std::cout << "[ gallon | quart | pint | cup | fluid ounce | tablespoon | teaspoon | liter | milliliter ]\n";
		while (true)
			if (std::find(list_volume_units.begin(), list_volume_units.end(), unit_b) != list_volume_units.end())
			{
				break;
			}
			else
			{
				std::cout << "UNIT B: ";
				std::getline(std::cin, unit_b);
			}
	}

	if (measurement == "weight")
	{
		std::vector<std::string> list_weight_units = {"pound", "kilogram"};
		std::cout << "[ pound | kilogram ]\n";
		while (true)
			if (std::find(list_weight_units.begin(), list_weight_units.end(), unit_a) != list_weight_units.end())
			{
				break;
			}
			else
			{
				std::cout << "UNIT A: ";
				std::getline(std::cin, unit_a);
			}

		std::cout << "[ pound | kilogram ]\n";
		while (true)
			if (std::find(list_weight_units.begin(), list_weight_units.end(), unit_b) != list_weight_units.end())
			{
				break;
			}
			else
			{
				std::cout << "UNIT B: ";
				std::getline(std::cin, unit_b);
			}
	}

	if (measurement == "time")
	{
		std::vector<std::string> list_time_units = { "second", "minute", "hour", "day", "week", "month", "year"};
		std::cout << "[ second | minute | hour | day | week | month | year ]\n";
		while (true)
			if (std::find(list_time_units.begin(), list_time_units.end(), unit_a) != list_time_units.end())
			{
				break;
			}
			else
			{
				std::cout << "UNIT A: ";
				std::getline(std::cin, unit_a);
			}

		std::cout << "[ second | minute | hour | day | week | month | year ]\n";
		while (true)
			if (std::find(list_time_units.begin(), list_time_units.end(), unit_b) != list_time_units.end())
			{
				break;
			}
			else
			{
				std::cout << "UNIT B: ";
				std::getline(std::cin, unit_b);
			}
	}

	if (measurement == "temperature")
	{
		std::vector<std::string> list_temperature_units = { "fahrenheit", "celsius", "kelvin"};
		std::cout << "[ fahrenheit | celsius | kelvin ]\n";
		while (true)
			if (std::find(list_temperature_units.begin(), list_temperature_units.end(), unit_a) != list_temperature_units.end())
			{
				break;
			}
			else
			{
				std::cout << "UNIT A: ";
				std::getline(std::cin, unit_a);
			}

		std::cout << "[ fahrenheit | celsius | kelvin ]\n";
		while (true)
			if (std::find(list_temperature_units.begin(), list_temperature_units.end(), unit_b) != list_temperature_units.end())
			{
				break;
			}
			else
			{
				std::cout << "UNIT B: ";
				std::getline(std::cin, unit_b);
			}
	}

	if (measurement == "energy")
	{
		std::vector<std::string> list_energy_units = { "joule", "watt hour", "foot pound" };

		std::cout << "[ joule | watt hour | foot pound ]\n";

		while (true)
			if (std::find(list_energy_units.begin(), list_energy_units.end(), unit_a) != list_energy_units.end())
			{
				break;
			}
			else
			{
				std::cout << "UNIT A: ";
				std::getline(std::cin, unit_a);
			}

		std::cout << "[ joule | watt hour | foot pound ]\n";

		while (true)
			if (std::find(list_energy_units.begin(), list_energy_units.end(), unit_b) != list_energy_units.end())
			{
				break;
			}
			else
			{
				std::cout << "UNIT B: ";
				std::getline(std::cin, unit_b);
			}
	}

	std::string sourceamount_toss;
	double amount_a = 0;

	while (true)
	{
		std::cout << "AMOUNT A: ";
		std::getline(std::cin, sourceamount_toss);
		std::stringstream sourceamount_ss(sourceamount_toss);
		if (sourceamount_ss >> amount_a && sourceamount_ss.eof())
		{
			break;
		}
	}

	// Section: Converter (necessary math)
	double amount_b = 0;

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
		if (unit_a == "fahrenheit")
		{
			if (unit_b == "celsius")
				amount_b = (5.0 / 9.0) * (amount_a - 32.0);
			if (unit_b == "kelvin")
				amount_b = (5.0 / 9.0) * (amount_a - 32.0) + 273.15;
		}
		if (unit_a == "celsius")
		{
			if (unit_b == "fahrenheit")
				amount_b = (9.0 / 5.0) * (amount_a)+32.0;
			if (unit_b == "kelvin")
				amount_b = amount_a + 273.15;
		}
		if (unit_a == "kelvin")
		{
			if (unit_b == "fahrenheit")
				amount_b = (9.0 / 5.0) * (amount_a - 273.15) + 32.0;
			if (unit_b == "celsius")
				amount_b = amount_a - 273.15;
		}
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

	// Section: Output
	std::cout << "AMOUNT B: " << amount_b;

	std::string kill_program;
	std::cout << "\nPRESS ENTER TO KILL PROGRAM: ";
	std::getline(std::cin, kill_program);
}