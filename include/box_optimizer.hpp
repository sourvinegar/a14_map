#include <utility>
#include <vector>

//include/box_optimizer.hpp
std::pair<int, int> find_box_fit_vector(const std::vector<int>& item_weights, int box_capacity);
std::pair<int, int> find_box_fit_umap(const std::vector<int>& item_weights, int box_capacity);
