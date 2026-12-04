
//include/customer_loyalty.hpp
#include <map>
#include <string>

std::map<int, std::string> loyalty_map();
std::string get_tier(const std::map<int, std::string>& tier_map, int score);
