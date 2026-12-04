#include "api_monitor.hpp"
#include <algorithm>


std::pair<std::vector<std::string>, int> frequent_endpoints(const
std::vector<std::string> &logs){

    if(logs.empty())
        return {{""}, 0};

    std::pair<std::vector<std::string>, int> output;
    std::vector<std::string> endpoints;
    std::unordered_map<std::string, int> frequency;
    std::string endpoint = "";
        int max = 0;

    for(int i = 0; i < logs.size(); i++){
        endpoint = logs.at(i);
        if(frequency.find(endpoint) == frequency.end())
            frequency.insert({endpoint, 0});
        frequency[endpoint] += 1;
    }

    for(const auto& x : frequency){
        if(x.second > max)
            max = x.second;
    }

    for(const auto& y : frequency){
        if(y.second == max)
            endpoints.push_back(y.first);
    }

    std::sort(endpoints.begin(), endpoints.end());
    output = std::make_pair(endpoints, max);

    return output;
}