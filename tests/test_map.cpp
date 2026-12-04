#define CATCH_CONFIG_MAIN
#include "catch2/catch.hpp"
#include "box_optimizer.hpp"
#include "cart_analysis.hpp"
#include "customer_loyalty.hpp"
#include "api_monitor.hpp"


TEST_CASE("Box Optimizer: Vector"){
    std::vector<int> item_weights = {10,20,30,40,50};
    int box_capacity = 70;
    std::pair<int, int> result = find_box_fit_vector(item_weights, box_capacity);
    std::pair<int, int> check = {1,4};
    REQUIRE(result.first == check.first);
    REQUIRE(result.second == check.second);

    box_capacity = 60;
    result = find_box_fit_vector(item_weights, box_capacity);
    check = {0,4};
    REQUIRE(result.first == check.first);
    REQUIRE(result.second == check.second);

    box_capacity = 100;
    result = find_box_fit_vector(item_weights, box_capacity);
    check = {-1,-1};
    REQUIRE(result.first == check.first);
    REQUIRE(result.second == check.second);

}

TEST_CASE("Box Optimizer: Unordered Map"){
    std::vector<int> item_weights = {10,20,30,40,50};
    int box_capacity = 70;
    std::pair<int, int> result = find_box_fit_umap(item_weights, box_capacity);
    std::pair<int, int> check = {1,4};
    REQUIRE(result.first == check.first);
    REQUIRE(result.second == check.second);

    box_capacity = 60;
    result = find_box_fit_vector(item_weights, box_capacity);
    check = {0,4};
    REQUIRE(result.first == check.first);
    REQUIRE(result.second == check.second);

    box_capacity = 100;
    result = find_box_fit_vector(item_weights, box_capacity);
    check = {-1,-1};
    REQUIRE(result.first == check.first);
    REQUIRE(result.second == check.second);
}

TEST_CASE("Cart Analysis"){
    const std::vector<std::vector<std::string>> input = {
        {"laptop", "mouse", "keyboard", "usb"},
        {"laptop", "mouse", "monitor"},
        {"mouse", "laptop", "webcam"}
    };

    std::vector<std::string> check = {"laptop", "mouse"};
    auto output = find_common_products(input);

    REQUIRE(output.size() == check.size());

    for(int i = 0; i < output.size(); i++)
        REQUIRE(check.at(i) ==  output.at(i));

    const std::vector<std::vector<std::string>> input2 = {
        {"laptop", "mouse", "keyboard", "usb"},
        {"laptop", "mouse", "monitor", "keyboard"},
        {"mouse", "laptop", "webcam", "keyboard"}
    };

    std::vector<std::string> check2 = { "keyboard","laptop", "mouse"};
    auto output2 = find_common_products(input2);

    for(int i = 0; i < output2.size(); i++)
        REQUIRE(check2.at(i) ==  output2.at(i));

}

TEST_CASE("Customer Loyalty"){
    int score = 0;
    REQUIRE(get_tier(loyalty_map(), score) == "Bronze");
    score = 499;
    REQUIRE(get_tier(loyalty_map(), score) == "Bronze");
    score = 500;
    REQUIRE(get_tier(loyalty_map(), score) == "Silver");
    score = 999;
    REQUIRE(get_tier(loyalty_map(), score) == "Silver");
    score = 1000;
    REQUIRE(get_tier(loyalty_map(), score) == "Gold");
    score = 1500;
    REQUIRE(get_tier(loyalty_map(), score) == "Gold");
    score = 2000;
    REQUIRE(get_tier(loyalty_map(), score) == "Platinum");
    score = 5000;
    REQUIRE(get_tier(loyalty_map(), score) == "Platinum");
}

TEST_CASE("API Monitor"){
const std::vector<std::string> input = {"/login", "/users", "/login", "/users", "/logout"};
std::pair<std::vector<std::string>, int> check = {{"/login", "/users"}, 2};

REQUIRE(check == frequent_endpoints(input));

std::vector<std::string> input2 = {};
check = {{""}, 0};

REQUIRE(check == frequent_endpoints(input2));
}