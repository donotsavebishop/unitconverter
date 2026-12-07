// NAME: unitconverter v0.2.4
// DATE: 20261206
// FILE: main.cpp
// DESC: Converts a selection of units in both directions.
// TODO:
// v0.2.4: Preparation update (file clarity/organization)
// v1.0.0: Graphical functionality

#include <iostream>
#include <sstream>
#include <vector>
//#include <algorithm>
#include "converter.h"

int main()
{
	// Variables
	std::string unit_a;
	std::string unit_b;
	double amount_a = 0.0;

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

	// Section: Output
	double amount_b = convert_value(measurement, unit_a, unit_b, amount_a);
	std::cout << "AMOUNT B: " << amount_b;

	std::string kill_program;
	std::cout << "\nPRESS ENTER TO KILL PROGRAM: ";
	std::getline(std::cin, kill_program);

	return 0;
}