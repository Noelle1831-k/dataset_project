#include "app.hpp"

static bool row_before(const Strategy &left, const Strategy &right) {
    if (left.power != right.power) {
        return left.power > right.power;
    }
    return left.sid < right.sid;
}

int winrate_bp(const Strategy &strat) {
    if (strat.games <= 0) {
        return 0;
    }
    return static_cast<int>((static_cast<long long>(strat.wins) * 10000) / strat.games);
}

int score_of(const Strategy &strat) {
    int base = winrate_bp(strat);
    base += strat.power / 100;
    base += strat.turns / 50;
    return base;
}

std::vector<Strategy> order_rows(const std::vector<Strategy> &rows) {
    std::vector<Strategy> copy = rows;
    std::sort(copy.begin(), copy.end(), row_before);
    return copy;
}

int median_power(const std::vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    std::vector<int> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    int n = static_cast<int>(ordered.size());
    int mid = n / 2;
    if (n % 2 == 1) {
        return ordered[static_cast<size_t>(mid)];
    }
    int sum = ordered[static_cast<size_t>(mid - 1)] + ordered[static_cast<size_t>(mid)];
    return sum / 2;
}

void spread(const std::vector<int> &values, int &high, int &low) {
    if (values.empty()) {
        high = 0;
        low = 0;
        return;
    }
    high = values[0];
    low = values[0];
    for (size_t i = 1; i < values.size(); i += 1) {
        if (values[i] > high) {
            high = values[i];
        }
        if (values[i] < low) {
            low = values[i];
        }
    }
}
