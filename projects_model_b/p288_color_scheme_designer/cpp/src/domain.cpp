#include "common.hpp"

using namespace std;
using namespace engine;

const vector<string> &engine::palette_roles() {
    static const vector<string> roles = {
        "primary", "accent", "neutral", "background", "text"
    };
    return roles;
}

int engine::role_bonus(const string &role) {
    if (role == "primary") {
        return 200;
    }
    if (role == "accent") {
        return 150;
    }
    if (role == "neutral") {
        return 100;
    }
    if (role == "background") {
        return 50;
    }
    return 0;
}

Color engine::dom_build(const string &ident, const string &hex_code, const string &role) {
    Color color;
    color.ident = ident;
    color.hex_code = hex_code;
    color.role = role;
    color.red = std::stoi(hex_code.substr(1, 2), nullptr, 16);
    color.green = std::stoi(hex_code.substr(3, 2), nullptr, 16);
    color.blue = std::stoi(hex_code.substr(5, 2), nullptr, 16);
    const i64 weighted = 2126LL * color.red + 7152LL * color.green + 722LL * color.blue;
    color.lum = static_cast<int>(weighted / 255);
    color.score = 10000 - std::abs(color.lum - 5000) + role_bonus(role);
    return color;
}

string engine::dom_render(const Color &color) {
    return "ROW id=" + color.ident + " hex=" + color.hex_code + " role=" + color.role +
           " lum=" + std::to_string(color.lum) + " score=" + std::to_string(color.score);
}
