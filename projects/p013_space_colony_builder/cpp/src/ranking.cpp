#include "app.hpp"

#include <algorithm>

int weight_for_type(int type_id) {
    const int weights[5] = {50, 40, 30, 20, 10};
    if (type_id < 0 || type_id >= 5) {
        return weights[4];
    }
    return weights[type_id];
}

int structure_score(const Structure &item) {
    return item.level * 1000 + weight_for_type(item.type);
}

std::vector<Structure> rank_structures(const State &state) {
    std::vector<Structure> ranked = state.structures;
    std::sort(ranked.begin(), ranked.end(),
              [](const Structure &left, const Structure &right) {
                  int left_score = structure_score(left);
                  int right_score = structure_score(right);
                  if (left_score != right_score) {
                      return left_score > right_score;
                  }
                  return left.id < right.id;
              });
    return ranked;
}
