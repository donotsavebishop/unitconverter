#pragma once
#include <string>
#include <map>
#include <vector>

double convert_value(const std::string& measurement, const std::string& unit_a, const std::string& unit_b, double amount_a);

std::vector<std::string> get_categories();
std::vector<std::string> get_units(const std::string& measurement);