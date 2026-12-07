#include "app.hpp"

namespace layout {

bool rank_less(const Shape &a, const Shape &b) {
    long long area_a = area_of(a);
    long long area_b = area_of(b);
    if (area_a != area_b) {
        return area_a > area_b;
    }
    if (a.layer != b.layer) {
        return a.layer < b.layer;
    }
    return a.id < b.id;
}

std::vector<Shape> rank_top(const std::vector<Shape> &shapes, int k) {
    std::vector<Shape> ordered = shapes;
    std::sort(ordered.begin(), ordered.end(), rank_less);
    int limit = k;
    if (limit > static_cast<int>(ordered.size())) {
        limit = static_cast<int>(ordered.size());
    }
    std::vector<Shape> entries;
    for (int i = 0; i < limit; i += 1) {
        entries.push_back(ordered[static_cast<std::size_t>(i)]);
    }
    return entries;
}

std::string format_top(const std::vector<Shape> &entries) {
    if (entries.empty()) {
        return "TOP 0 -";
    }
    std::string text = "TOP " + std::to_string(entries.size()) + " ";
    for (std::size_t i = 0; i < entries.size(); i += 1) {
        if (i > 0) {
            text.push_back(',');
        }
        text += entries[i].id;
        text.push_back(':');
        text += std::to_string(area_of(entries[i]));
    }
    return text;
}

void apply_top(State &state, const std::vector<std::string> &tokens,
               std::vector<std::string> &out) {
    if (tokens.size() != 2) {
        out.push_back("ERR ARG");
        return;
    }
    int k = 0;
    int status = parse_int(tokens[1], 1, 4096, k);
    if (status != OK_STATUS) {
        out.push_back(int_error(status));
        return;
    }
    std::vector<Shape> entries = rank_top(state.shapes, k);
    out.push_back(format_top(entries));
}

}  // namespace layout
