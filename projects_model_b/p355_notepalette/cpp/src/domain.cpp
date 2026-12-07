#include "common.hpp"

namespace engine {
using namespace std;

const vector<string>& categories() {
    static const vector<string> values = {"warm", "cool", "pastel", "neutral", "vivid"};
    return values;
}

const vector<string>& layouts() {
    static const vector<string> values = {"grid", "row", "mosaic"};
    return values;
}

const vector<string>& roles() {
    static const vector<string> values = {"base", "accent", "neutral"};
    return values;
}

Color make_color(const string& token, const string& role, const string& note) {
    const i64 r = stoi(token.substr(0, 2), nullptr, 16);
    const i64 g = stoi(token.substr(2, 2), nullptr, 16);
    const i64 b = stoi(token.substr(4, 2), nullptr, 16);
    const i64 mx = max(r, max(g, b));
    const i64 mn = min(r, min(g, b));
    const i64 delta = mx - mn;
    i64 hue = 0;
    if (delta != 0) {
        if (mx == r) {
            i64 numerator = g - b;
            if (numerator < 0) numerator += 6 * delta;
            hue = (60 * numerator) / delta;
        } else if (mx == g) {
            hue = (60 * (2 * delta + b - r)) / delta;
        } else {
            hue = (60 * (4 * delta + r - g)) / delta;
        }
        hue %= 360;
    }
    const i64 sat = mx == 0 ? 0 : (delta * 10000) / mx;
    const i64 val = (mx * 10000) / 255;
    const i64 lum = (299 * r + 587 * g + 114 * b) / 1000;
    return Color{token, role, note, hue, sat, val, lum};
}

Palette make_palette(const string& pid, const string& name,
                     const string& category, const string& layout) {
    return Palette{pid, name, category, layout, {}};
}

vector<Color> copy_colors(const vector<Color>& colors) {
    return colors;
}
}
