#include <utility>
#include <vector>
#include <unordered_map>
#include "box_optimizer.hpp"

std::pair<int, int> find_box_fit_vector(const std::vector<int>& item_weights, int box_capacity){
    int sum = 0;

    for(int i = 0; i < item_weights.size(); i++){
        for(int j = 0; j < item_weights.size(); j++){
            sum = item_weights.at(i) + item_weights.at(j);
            if(item_weights.at(i) != item_weights.at(j)){
                if(sum == box_capacity){
                    return std::make_pair(i, j);
                }
            }
        }
    }

    return std::make_pair(-1,-1);
}
std::pair<int, int> find_box_fit_umap(const std::vector<int>& item_weights, int
box_capacity){
    std::unordered_map<int, int> map;
    int target = 0;
    for(int i = 0; i < item_weights.size(); i++){
        map.emplace(item_weights.at(i), i);
    }
    for(int j = 0; j < item_weights.size(); j++){
        target = box_capacity - item_weights.at(j);
        auto search = map.find(target);
        if(search != map.end()){
            return std::make_pair(j, search->second);
        }
    }

    return std::make_pair(-1,-1);
}