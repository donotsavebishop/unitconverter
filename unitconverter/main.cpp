// FILE: universalcalculator v0.2.0
// DATE: 20261205

#include <iostream>
#include <sstream>
#include <vector>
#include <algorithm>

int main()
{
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
	double amount_b = 0;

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

	if (measurement == "distance")
	{
		if (unit_a == "foot")
		{
			if (unit_b == "mile")
				amount_b = amount_a * 0.000189394;
			if (unit_b == "meter")
				amount_b = amount_a * 0.3048;
		}
		if (unit_a == "mile")
		{
			if (unit_b == "foot")
				amount_b = amount_a * 5280;
			if (unit_b == "meter")
				amount_b = amount_a * 1609.34405;
		}
		if (unit_a == "meter")
		{
			if (unit_b == "foot")
				amount_b = amount_a * 3.28084;
			if (unit_b == "mile")
				amount_b = amount_a * 0.000621371;
		}
	}

	if (measurement == "volume")
	{
		if (unit_a == "gallon")
		{
			if (unit_b == "quart")
				amount_b = amount_a * 4;
			if (unit_b == "pint")
				amount_b = amount_a * 8;
			if (unit_b == "cup")
				amount_b = amount_a * 16;
			if (unit_b == "fluid ounce")
				amount_b = amount_a * 128;
			if (unit_b == "tablespoon")
				amount_b = amount_a * 256;
			if (unit_b == "teaspoon")
				amount_b = amount_a * 768;
			if (unit_b == "liter")
				amount_b = amount_a * 3.78541;
			if (unit_b == "milliliter")
				amount_b = amount_a * 3785.41;
		}
		if (unit_a == "quart")
		{
			if (unit_b == "gallon")
				amount_b = amount_a * 0.25;
			if (unit_b == "pint")
				amount_b = amount_a * 2;
			if (unit_b == "cup")
				amount_b = amount_a * 4;
			if (unit_b == "fluid ounce")
				amount_b = amount_a * 32;
			if (unit_b == "tablespoon")
				amount_b = amount_a * 64;
			if (unit_b == "teaspoon")
				amount_b = amount_a * 192;
			if (unit_b == "liter")
				amount_b = amount_a * 0.946353;
			if (unit_b == "milliliter")
				amount_b = amount_a * 946.353;
		}
		if (unit_a == "pint")
		{
			if (unit_b == "gallon")
				amount_b = amount_a * 0.125;
			if (unit_b == "quart")
				amount_b = amount_a * 0.5;
			if (unit_b == "cup")
				amount_b = amount_a * 2;
			if (unit_b == "fluid ounce")
				amount_b = amount_a * 16;
			if (unit_b == "tablespoon")
				amount_b = amount_a * 32;
			if (unit_b == "teaspoon")
				amount_b = amount_a * 96;
			if (unit_b == "liter")
				amount_b = amount_a * 0.473176;
			if (unit_b == "milliliter")
				amount_b = amount_a * 473.176;
		}
		if (unit_a == "cup")
		{
			if (unit_b == "gallon")
				amount_b = amount_a * 0.0625;
			if (unit_b == "quart")
				amount_b = amount_a * 0.25;
			if (unit_b == "pint")
				amount_b = amount_a * 0.5;
			if (unit_b == "fluid ounce")
				amount_b = amount_a * 8;
			if (unit_b == "tablespoon")
				amount_b = amount_a * 16;
			if (unit_b == "teaspoon")
				amount_b = amount_a * 48;
			if (unit_b == "liter")
				amount_b = amount_a * 0.2365882365;
			if (unit_b == "milliliter")
				amount_b = amount_a * 236.5882365;
		}
		if (unit_a == "fluid ounce")
		{
			if (unit_b == "gallon")
				amount_b = amount_a * 0.0078125;
			if (unit_b == "quart")
				amount_b = amount_a * 0.03125;
			if (unit_b == "pint")
				amount_b = amount_a * 0.0625;
			if (unit_b == "cup")
				amount_b = amount_a * 0.125;
			if (unit_b == "tablespoon")
				amount_b = amount_a * 2;
			if (unit_b == "teaspoon")
				amount_b = amount_a * 6;
			if (unit_b == "liter")
				amount_b = amount_a * 0.0295735;
			if (unit_b == "milliliter")
				amount_b = amount_a * 29.5735;
		}
		if (unit_a == "tablespoon")
		{
			if (unit_b == "gallon")
				amount_b = amount_a * 0.00390625;
			if (unit_b == "quart")
				amount_b = amount_a * 0.015625;
			if (unit_b == "pint")
				amount_b = amount_a * 0.03125;
			if (unit_b == "cup")
				amount_b = amount_a * 0.0625;
			if (unit_b == "fluid ounce")
				amount_b = amount_a * 0.5;
			if (unit_b == "teaspoon")
				amount_b = amount_a * 3;
			if (unit_b == "liter")
				amount_b = amount_a * 0.0147868;
			if (unit_b == "milliliter")
				amount_b = amount_a * 14.7868;
		}
		if (unit_a == "teaspoon")
		{
			if (unit_b == "gallon")
				amount_b = amount_a * 0.00130208;
			if (unit_b == "quart")
				amount_b = amount_a * 0.00520833;
			if (unit_b == "pint")
				amount_b = amount_a * 0.0104167;
			if (unit_b == "cup")
				amount_b = amount_a * 0.02083;
			if (unit_b == "fluid ounce")
				amount_b = amount_a * 0.16666667;
			if (unit_b == "tablespoon")
				amount_b = amount_a * 0.33333333;
			if (unit_b == "liter")
				amount_b = amount_a * 0.00492892;
			if (unit_b == "milliliter")
				amount_b = amount_a * 4.92892;
		}
		if (unit_a == "liter")
		{
			if (unit_b == "gallon")
				amount_b = amount_a * 0.264172;
			if (unit_b == "quart")
				amount_b = amount_a * 1.05669;
			if (unit_b == "pint")
				amount_b = amount_a * 2.11338;
			if (unit_b == "cup")
				amount_b = amount_a * 4.2268;
			if (unit_b == "fluid ounce")
				amount_b = amount_a * 33.814;
			if (unit_b == "tablespoon")
				amount_b = amount_a * 67.628;
			if (unit_b == "teaspoon")
				amount_b = amount_a * 202.884;
			if (unit_b == "milliliter")
				amount_b = amount_a * 1000;
		}
		if (unit_a == "milliliter")
		{
			if (unit_b == "gallon")
				amount_b = amount_a * 0.000264172;
			if (unit_b == "quart")
				amount_b = amount_a * 0.00105669;
			if (unit_b == "pint")
				amount_b = amount_a * 0.00211338;
			if (unit_b == "cup")
				amount_b = amount_a * 0.0042268;
			if (unit_b == "fluid ounce")
				amount_b = amount_a * 0.033814;
			if (unit_b == "tablespoon")
				amount_b = amount_a * 0.067628;
			if (unit_b == "teaspoon")
				amount_b = amount_a * 0.202884;
			if (unit_b == "liter")
				amount_b = amount_a * 0.001;
		}
	}

	if (measurement == "weight")
	{
		if (unit_a == "pound")
		{
			if (unit_b == "kilogram")
				amount_b = amount_a * 0.453592;
		}
		if (unit_a == "kilogram")
		{
			if (unit_b == "pound")
				amount_b = amount_a * 2.20462;
		}
	}

	if (measurement == "time")
	{
		if (unit_a == "second")
		{
			if (unit_b == "minute")
				amount_b = amount_a * 0.01666666667;
			if (unit_b == "hour")
				amount_b = amount_a * 0.00027777778;
			if (unit_b == "day")
				amount_b = amount_a * 0.000011574;
			if (unit_b == "week")
				amount_b = amount_a * 0.0000016534;
			if (unit_b == "month")
				amount_b = amount_a * 0.00000038052;
			if (unit_b == "year")
				amount_b = amount_a * 0.00000003171;
		}
		if (unit_a == "minute")
		{
			if (unit_b == "second")
				amount_b = amount_a * 60;
			if (unit_b == "hour")
				amount_b = amount_a * 0.0166666667;
			if (unit_b == "day")
				amount_b = amount_a * 0.000694444;
			if (unit_b == "week")
				amount_b = amount_a * 0.000099206;
			if (unit_b == "month")
				amount_b = amount_a * 0.000022831;
			if (unit_b == "year")
				amount_b = amount_a * 0.0000019026;
		}
		if (unit_a == "hour")
		{
			if (unit_b == "second")
				amount_b = amount_a * 3600;
			if (unit_b == "minute")
				amount_b = amount_a * 60;
			if (unit_b == "day")
				amount_b = amount_a * 0.041666667;
			if (unit_b == "week")
				amount_b = amount_a * 0.00595238;
			if (unit_b == "month")
				amount_b = amount_a * 0.00136986;
			if (unit_b == "year")
				amount_b = amount_a * 0.000114155;
		}
		if (unit_a == "day")
		{
			if (unit_b == "second")
				amount_b = amount_a * 86400;
			if (unit_b == "minute")
				amount_b = amount_a * 1440;
			if (unit_b == "hour")
				amount_b = amount_a * 24;
			if (unit_b == "week")
				amount_b = amount_a * 0.142857;
			if (unit_b == "month")
				amount_b = amount_a * 0.0328767;
			if (unit_b == "year")
				amount_b = amount_a * 0.00273973;
		}
		if (unit_a == "week")
		{
			if (unit_b == "second")
				amount_b = amount_a * 604800;
			if (unit_b == "minute")
				amount_b = amount_a * 10080;
			if (unit_b == "hour")
				amount_b = amount_a * 168;
			if (unit_b == "day")
				amount_b = amount_a * 7;
			if (unit_b == "month")
				amount_b = amount_a * 0.230137;
			if (unit_b == "year")
				amount_b = amount_a * 0.0191781;
		}
		if (unit_a == "month")
		{
			if (unit_b == "second")
				amount_b = amount_a * 2628000;
			if (unit_b == "minute")
				amount_b = amount_a * 43800;
			if (unit_b == "hour")
				amount_b = amount_a * 730.001;
			if (unit_b == "day")
				amount_b = amount_a * 30.4167;
			if (unit_b == "week")
				amount_b = amount_a * 4.34524;
			if (unit_b == "year")
				amount_b = amount_a * 0.0833334;
		}
		if (unit_a == "year")
		{
			if (unit_b == "second")
				amount_b = amount_a * 31540000;
			if (unit_b == "minute")
				amount_b = amount_a * 525600;
			if (unit_b == "hour")
				amount_b = amount_a * 8760;
			if (unit_b == "day")
				amount_b = amount_a * 365;
			if (unit_b == "week")
				amount_b = amount_a * 52.1429;
			if (unit_b == "month")
				amount_b = amount_a * 12;
		}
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
				amount_b = (9.0 / 5.0) * (amount_a) + 32.0;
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
		if (unit_a == "joule")
		{
			if (unit_b == "watt hour")
				amount_b = amount_a * 0.000277777778;
			if (unit_b == "foot pound")
				amount_b = amount_a * 0.737562;
		}
		if (unit_a == "watt hour")
		{
			if (unit_b == "joule")
				amount_b = amount_a * 3600;
			if (unit_b == "foot pound")
				amount_b = amount_a * 2655.22;
		}
		if (unit_a == "foot pound")
		{
			if (unit_b == "joule")
				amount_b = amount_a * 1.35582;
			if (unit_b == "watt hour")
				amount_b = amount_a * 0.000376616;
		}
	}

	std::cout << "AMOUNT B: " << amount_b;

	std::string kill_program;
	std::cout << "\nPRESS ENTER TO KILL PROGRAM: ";
	std::getline(std::cin, kill_program);
}