#include "app.hpp"

#include <algorithm>

namespace {

bool rank_less(const Route &left, const Route &right) {
    long long left_score = left.pace_score();
    long long right_score = right.pace_score();
    if (left_score != right_score) {
        return left_score > right_score;
    }
    if (left.cost != right.cost) {
        return left.cost < right.cost;
    }
    return left.rid < right.rid;
}

}  // namespace

std::string format_ranking(const std::vector<Route> &picked) {
    if (picked.empty()) {
        return "OK RANK 0 -";
    }
    std::string text = "OK RANK " + std::to_string(picked.size()) + " ";
    for (std::size_t index = 0; index < picked.size(); ++index) {
        if (index > 0) {
            text += ",";
        }
        text += picked[index].rid + ":" + std::to_string(picked[index].pace_score());
    }
    return text;
}

std::string rank_command(Store &state, const std::string &mode, long long limit) {
    std::vector<Route> picked = by_mode(state, mode);
    std::sort(picked.begin(), picked.end(), rank_less);
    if (limit <= 0) {
        return format_ranking(std::vector<Route>());
    }
    if (static_cast<std::size_t>(limit) < picked.size()) {
        picked.resize(static_cast<std::size_t>(limit));
    }
    return format_ranking(picked);
}
