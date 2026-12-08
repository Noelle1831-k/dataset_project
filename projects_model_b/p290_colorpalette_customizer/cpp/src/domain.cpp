#include "common.hpp"

namespace engine {
using namespace std;

bool dom_valid_id(const string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (const char ch : text) {
        const bool digit = ch >= '0' && ch <= '9';
        const bool upper = ch >= 'A' && ch <= 'Z';
        const bool lower = ch >= 'a' && ch <= 'z';
        if (!digit && !upper && !lower && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

string dom_checked_id(const string &text) {
    if (!dom_valid_id(text)) {
        throw Fault{"BAD_ARG"};
    }
    return text;
}

int dom_clamp(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

Color dom_make_color(const string &ident, int hue, int sat, int light, int contrast) {
    dom_checked_id(ident);
    if (hue < 0 || hue > 359) {
        throw Fault{"RANGE"};
    }
    for (const int value : {sat, light, contrast}) {
        if (value < 0 || value > 100) {
            throw Fault{"RANGE"};
        }
    }
    return Color{ident, hue, sat, light, contrast};
}

Color dom_adjust_color(const Color &color, int hue_delta, int sat_delta,
                       int light_delta, int contrast_delta) {
    const int hue = ((color.hue + hue_delta) % 360 + 360) % 360;
    return Color{
        color.ident,
        hue,
        dom_clamp(color.sat + sat_delta),
        dom_clamp(color.light + light_delta),
        dom_clamp(color.contrast + contrast_delta),
    };
}

int dom_vibrancy(const Color &color) {
    return 2 * color.sat + color.contrast + (100 - std::abs(color.light - 50));
}

void dom_validate_metric(const string &metric) {
    const vector<string> allowed = {"vibrancy", "sat", "light", "hue", "contrast"};
    if (find(allowed.begin(), allowed.end(), metric) == allowed.end()) {
        throw Fault{"BAD_ARG"};
    }
}

int dom_metric_value(const Color &color, const string &metric) {
    dom_validate_metric(metric);
    if (metric == "vibrancy") {
        return dom_vibrancy(color);
    }
    if (metric == "sat") {
        return color.sat;
    }
    if (metric == "light") {
        return color.light;
    }
    if (metric == "hue") {
        return color.hue;
    }
    return color.contrast;
}

}  // namespace engine
