#include "common.hpp"

using namespace std;

namespace engine {

i64 trunc_div(i64 value, i64 divisor) {
    i64 sign = value < 0 ? -1 : 1;
    return sign * (std::abs(value) / divisor);
}

i64 mean_bp(i64 total, i64 count) {
    if (count <= 0) {
        return 0;
    }
    return trunc_div(total * 10000, count);
}

i64 median_value(const vector<i64>& values, size_t count) {
    if (count % 2 == 1) {
        return values[count / 2];
    }
    i64 left = values[count / 2 - 1];
    i64 right = values[count / 2];
    return trunc_div(left + right, 2);
}

i64 percentile_nearest(const vector<i64>& values, size_t count, i64 percent) {
    i64 rank = (static_cast<i64>(count) * percent + 99) / 100;
    if (rank < 1) {
        rank = 1;
    }
    if (rank > static_cast<i64>(count)) {
        rank = static_cast<i64>(count);
    }
    return values[static_cast<size_t>(rank - 1)];
}

i64 count_outliers(const vector<i64>& values, i64 center) {
    i64 total = 0;
    for (i64 value : values) {
        i64 distance = value - center;
        if (distance < 0) {
            distance = -distance;
        }
        if (distance >= OUTLIER_DELTA) {
            total += 1;
        }
    }
    return total;
}

vector<string> report_game(const Registry& registry, const vector<string>& tokens) {
    expect_arity(tokens, 2, 2);
    string game = decode_game(tokens[1]);
    vector<Player> rows = registry.game_players(game);
    if (rows.empty()) {
        return {"OK REPORT game=" + game + " count=0"};
    }
    vector<i64> values;
    for (const Player& player : rows) {
        values.push_back(player.score);
    }
    sort(values.begin(), values.end());
    size_t count = values.size();
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    i64 center = median_value(values, count);
    return {"OK REPORT game=" + game + " count=" + to_string(count) + " total=" +
            to_string(total) + " min=" + to_string(values.front()) + " max=" +
            to_string(values.back()) + " mean_bp=" + to_string(mean_bp(total, static_cast<i64>(count))) +
            " median_bp=" + to_string(center * 10000) + " p90=" +
            to_string(percentile_nearest(values, count, 90)) + " outliers=" +
            to_string(count_outliers(values, center))};
}

string render_error(const LexError& error) {
    return "ERR " + error.code + " " + error.field + "=" + error.value;
}

}  // namespace engine
