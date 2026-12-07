#include "app.hpp"

namespace {

long long div_trunc(long long numerator, long long denominator) {
    if (numerator >= 0) {
        return numerator / denominator;
    }
    return -((-numerator) / denominator);
}

int mix_channel(int low, int high, int rise, int run) {
    long long value = static_cast<long long>(low) +
        div_trunc(static_cast<long long>(high - low) * rise, run);
    if (value < 0) {
        return 0;
    }
    if (value > 255) {
        return 255;
    }
    return static_cast<int>(value);
}

}  // namespace

std::vector<int> blend_color(const Store &store, int pos) {
    std::vector<Stop> ordered = store.ordered();
    if (ordered.empty()) {
        return std::vector<int>();
    }
    const Stop &first = ordered[0];
    if (pos <= first.pos) {
        return {first.r, first.g, first.b, first.a};
    }
    int highest_pos = ordered.back().pos;
    const Stop *highest = &ordered[0];
    for (std::size_t index = 0; index < ordered.size(); ++index) {
        if (ordered[index].pos == highest_pos) {
            highest = &ordered[index];
            break;
        }
    }
    if (pos >= highest_pos) {
        return {highest->r, highest->g, highest->b, highest->a};
    }
    const Stop *lower = nullptr;
    const Stop *upper = nullptr;
    for (std::size_t index = 0; index < ordered.size(); ++index) {
        const Stop &item = ordered[index];
        if (item.pos == pos) {
            return {item.r, item.g, item.b, item.a};
        }
        if (item.pos < pos) {
            if (lower == nullptr || item.pos > lower->pos) {
                lower = &item;
            }
        } else if (upper == nullptr) {
            upper = &item;
        }
    }
    int run = upper->pos - lower->pos;
    int rise = pos - lower->pos;
    int red = mix_channel(lower->r, upper->r, rise, run);
    int green = mix_channel(lower->g, upper->g, rise, run);
    int blue = mix_channel(lower->b, upper->b, rise, run);
    int alpha = mix_channel(lower->a, upper->a, rise, run);
    return {red, green, blue, alpha};
}

std::vector<std::string> format_listing(const Store &store) {
    std::vector<Stop> ordered = store.ordered();
    std::vector<std::string> lines;
    lines.push_back("OK LIST " + std::to_string(ordered.size()));
    for (std::size_t index = 0; index < ordered.size(); ++index) {
        const Stop &item = ordered[index];
        lines.push_back("ITEM " + item.sid + " " + std::to_string(item.pos) + " " +
            std::to_string(item.r) + " " + std::to_string(item.g) + " " +
            std::to_string(item.b) + " " + std::to_string(item.a));
    }
    return lines;
}
