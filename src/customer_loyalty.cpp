
#include "customer_loyalty.hpp"

std::map<int, std::string> loyalty_map(){
    std::map<int, std::string> loyalty = {
        {0,"Bronze"},
        {500, "Silver"},
        {1000, "Gold"},
        {2000, "Platinum"}};
    return loyalty;
}
std::string get_tier(const std::map<int, std::string>& tier_map, int score){
    auto it = tier_map.lower_bound(score);
    if((*it).first == score){
        return (*it).second;
    }
    else{
        it--;
        return (*it).second;
    }
}
