#include "app.hpp"

#include <algorithm>
#include <cstddef>
#include <sstream>

int wellness(const Animal &animal) {
    int base = animal.health * 4;
    int youth = (40 - animal.age) * 2;
    int nutrition = animal.food;
    if (nutrition > 30) {
        nutrition = 30;
    }
    int habitat = (animal.zone[0] - 'A') * 5;
    return clamp_value(base + youth + nutrition + habitat, 0, 1000);
}

std::vector<Ranked> score_all(const State &state) {
    std::vector<Ranked> ranked;
    for (std::size_t i = 0; i < state.animals.size(); i += 1) {
        Ranked row;
        row.score = wellness(state.animals[i]);
        row.id = state.animals[i].id;
        ranked.push_back(row);
    }
    std::sort(ranked.begin(), ranked.end(),
              [](const Ranked &left, const Ranked &right) {
                  if (left.score != right.score) {
                      return left.score > right.score;
                  }
                  return left.id < right.id;
              });
    return ranked;
}

std::string top(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR ARGS";
    }
    int limit = 0;
    if (!parse_range(tokens[1], 1, 50, limit)) {
        return "ERR RANGE";
    }
    std::vector<Ranked> ranked = score_all(state);
    std::size_t taken = static_cast<std::size_t>(limit);
    if (taken > ranked.size()) {
        taken = ranked.size();
    }
    std::ostringstream out;
    out << "TOP " << taken;
    std::size_t index = 0;
    while (index < taken) {
        out << "\n" << (index + 1) << " " << ranked[index].id << " "
            << ranked[index].score;
        index += 1;
    }
    return out.str();
}
