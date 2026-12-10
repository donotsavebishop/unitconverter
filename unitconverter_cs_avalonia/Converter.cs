using System;
using System.Collections.Generic;
using System.Data;
using System.Linq;
using System.Net.NetworkInformation;
using System.Text;

namespace unitconverter_cs_avalonia
{
	public static class Converter
	{
		private static readonly Dictionary<string, Dictionary<string, double>> UnitFactors = new Dictionary<string, Dictionary<string, double>>()
		{
			["distance"] = new Dictionary<string, double>()
			{
				["foot"] = 1.0,
				["mile"] = 5280.0,
				["meter"] = 3.28084
			},
			["volume"] = new Dictionary<string, double>()
			{
				["teaspoon"] = 1.0,
				["tablespoon"] = 3.0,
				["fluid ounce"] = 6.0,
				["cup"] = 48.0,
				["pint"] = 96.0,
				["quart"] = 192.0,
				["gallon"] = 768.0,
				["milliliter"] = 1.0,
				["liter"] = 1.0
			},
			["weight"] = new Dictionary<string, double>()
			{
				["pound"] = 1.0,
				["kilogram"] = 2.20462
			},
			["energy"] = new Dictionary<string, double>()
			{
				["foot pound"] = 1.0,
				["joule"] = 0.737562,
				["watt hour"] = 2655.22
			},
			["temperature"] = new Dictionary<string, double>()
			{
				["fahrenheit"] = 0.0,
				["celsius"] = 0.0,
				["kelvin"] = 0.0
			},
			["time"] = new Dictionary<string, double>()
			{
				["second"] = 1.0,
				["minute"] = 60.0,
				["hour"] = 3600.0,
				["day"] = 86400.0,
				["week"] = 604800.0,
				["month"] = 2628000.0,
				["year"] = 31540000.0
			}
		};

		public static List<string> GetCategories()
		{
			return UnitFactors.Keys.ToList();
		}

		public static List<string> GetUnits(string measurement)
		{
			if (UnitFactors.TryGetValue(measurement, out var units))
			{
				return units.Keys.ToList();
			}
			return new List<string>();
		}

		public static double ConvertValue(string measurement, string unit_0, string unit_1, double amount_0)
		{
			if (unit_0 == unit_1)
				return amount_0;

			if (measurement == "temperature")
				return ConvertTemperature(unit_0, unit_1, amount_0);

			if (UnitFactors.TryGetValue(measurement, out var units) &&
			    units.TryGetValue(unit_0, out double factor_0) &&
				units.TryGetValue(unit_1, out double factor_1))
			{
				double inBaseUnit = amount_0 * factor_0;
				return inBaseUnit / factor_1;
			}

			return 0.0;
		}

		private static double ConvertTemperature(string unit_0, string unit_1, double amount_0)
		{
			double celsius = unit_0 switch
			{
				"celsius" => amount_0,
				"fahrenheit" => (amount_0 - 32.0) * 5.0 / 9.0,
				"kelvin" => amount_0 - 273.15,
				_ => amount_0
			};

			return unit_1 switch
			{
				"celsius" => celsius,
				"fahrenheit" => (celsius * 9.0 / 5.0) + 32.0,
				"kelvin" => celsius + 273.15,
				_ => 0.0
			};
		}
	}
}
