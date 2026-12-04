#include "cart_analysis.hpp"
#include <algorithm>



std::vector<std::string> find_common_products(const std::vector<std::vector<std::string>>& carts){
    std::unordered_map<std::string, int> product_count;
    std::vector<std::string> output = {};
    std::string item = "";

    for(int i = 0; i < carts.size(); i++){
        for(int j = 0; j < carts.at(i).size(); j++){
            item = carts.at(i).at(j);
            if(product_count.find(item) == product_count.end())
                product_count.insert({item, 0});
            product_count[item] += 1;
        }
    }
    for(const auto& x : product_count){
        if(x.second == carts.size()){
            output.push_back(x.first);
        }
    }
    std::sort(output.begin(), output.end());
    return output;
}