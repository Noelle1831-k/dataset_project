#include "app.hpp"

#include <algorithm>
#include <utility>

std::string runTop(GameState &state, const std::vector<std::string> &args) {
    if (!state.initialized) {
        return fail("E_STATE");
    }
    if (args.size() != 1) {
        return fail("E_ARGS");
    }
    long long limit = 0;
    if (!parseInteger(args[0], 0, 100, limit)) {
        return fail("E_ARGS");
    }
    std::vector<std::pair<long long, std::string> > ranked;
    std::vector<Unit *> units = activeUnits(state);
    for (std::size_t i = 0; i < units.size(); ++i) {
        ranked.push_back(std::make_pair(unitPower(*units[i]), units[i]->id));
    }
    std::sort(ranked.begin(), ranked.end(),
        [](const std::pair<long long, std::string> &left,
           const std::pair<long long, std::string> &right) {
            if (left.first != right.first) {
                return left.first > right.first;
            }
            return left.second < right.second;
        });
    std::size_t count = ranked.size();
    if (static_cast<long long>(count) > limit) {
        count = static_cast<std::size_t>(limit);
    }
    std::string output = "TOP " + std::to_string(limit) + " " + std::to_string(count);
    for (std::size_t i = 0; i < count; ++i) {
        output += "\nRANK " + std::to_string(i + 1) + " " + ranked[i].second +
            " " + std::to_string(ranked[i].first);
    }
    return output;
}
