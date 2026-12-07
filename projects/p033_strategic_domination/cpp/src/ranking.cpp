#include "app.hpp"

static bool betterProvince(const Province &left, const Province &right) {
    int leftScore = provinceScore(left);
    int rightScore = provinceScore(right);
    if (leftScore != rightScore) {
        return leftScore > rightScore;
    }
    return left.pid < right.pid;
}

std::string rankCommand(const GameState &state, int k) {
    if (state.n <= 0) {
        return "ERR STATE";
    }
    if (k < 1) {
        return "ERR ARG";
    }
    int limit = k <= state.n ? k : state.n;
    std::vector<Province> ordered = state.provinces;
    std::sort(ordered.begin(), ordered.end(), betterProvince);
    std::ostringstream output;
    for (int index = 0; index < limit; ++index) {
        if (index > 0) {
            output << "\n";
        }
        const Province &province = ordered[static_cast<std::size_t>(index)];
        output << "RANK " << province.pid << " " << provinceScore(province)
               << " " << province.owner;
    }
    return limit > 0 ? output.str() : "ERR ARG";
}
