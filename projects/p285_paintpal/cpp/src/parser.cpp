#include "app.hpp"

#include <sstream>

namespace paintpal {
namespace parser {

std::vector<std::string> tokenize(const std::string &line) {
    std::istringstream stream(line);
    std::vector<std::string> tokens;
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_uint(const std::string &token, int &value) {
    if (token.empty()) {
        return false;
    }
    long long number = 0;
    for (std::size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        number = number * 10 + (ch - '0');
        if (number > 1000000000LL) {
            return false;
        }
    }
    value = static_cast<int>(number);
    return true;
}

bool valid_id(const std::string &token) {
    if (token.empty() || token.size() > 24) {
        return false;
    }
    for (std::size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool valid_color(const std::string &token) {
    if (token.size() != 7 || token[0] != '#') {
        return false;
    }
    for (std::size_t i = 1; i < token.size(); i += 1) {
        char ch = token[i];
        bool digit = ch >= '0' && ch <= '9';
        bool lower = ch >= 'a' && ch <= 'f';
        bool upper = ch >= 'A' && ch <= 'F';
        if (!digit && !lower && !upper) {
            return false;
        }
    }
    return true;
}

bool int_in(const std::string &token, int low, int high, int &value, std::string &err) {
    int parsed = 0;
    if (!parse_uint(token, parsed)) {
        err = "ERR NUMBER";
        return false;
    }
    if (parsed < low || parsed > high) {
        err = "ERR RANGE";
        return false;
    }
    value = parsed;
    return true;
}

bool parse_stroke(const std::vector<std::string> &args, Item &item, std::string &err) {
    if (args.size() != 11) {
        err = "ERR SYNTAX";
        return false;
    }
    if (!valid_id(args[0])) {
        err = "ERR ID";
        return false;
    }
    int layer = 0;
    int x = 0;
    int y = 0;
    int w = 0;
    int h = 0;
    if (!int_in(args[1], 0, 31, layer, err)) {
        return false;
    }
    if (!int_in(args[2], 0, 10000, x, err)) {
        return false;
    }
    if (!int_in(args[3], 0, 10000, y, err)) {
        return false;
    }
    if (!int_in(args[4], 1, 10000, w, err)) {
        return false;
    }
    if (!int_in(args[5], 1, 10000, h, err)) {
        return false;
    }
    if (!valid_color(args[6])) {
        err = "ERR COLOR";
        return false;
    }
    if (args[7] != "PENCIL" && args[7] != "AIRBRUSH" &&
        args[7] != "MARKER" && args[7] != "SPRAY") {
        err = "ERR VALUE";
        return false;
    }
    int size = 0;
    if (!int_in(args[8], 1, 200, size, err)) {
        return false;
    }
    int opacity = 0;
    if (!int_in(args[9], 0, 100, opacity, err)) {
        return false;
    }
    if (args[10] != "NORMAL" && args[10] != "MULTIPLY" &&
        args[10] != "SCREEN" && args[10] != "OVERLAY") {
        err = "ERR VALUE";
        return false;
    }
    item.id = args[0];
    item.layer = layer;
    item.x = x;
    item.y = y;
    item.w = w;
    item.h = h;
    item.color = args[6];
    item.brush = args[7];
    item.size = size;
    item.opacity = opacity;
    item.blend = args[10];
    return true;
}

bool parse_modify(const std::vector<std::string> &args, std::string &ident,
                  std::string &field, std::string &value, std::string &err) {
    if (args.size() != 3) {
        err = "ERR SYNTAX";
        return false;
    }
    ident = args[0];
    field = args[1];
    value = args[2];
    bool known = field == "layer" || field == "x" || field == "y" || field == "w" ||
                 field == "h" || field == "color" || field == "brush" ||
                 field == "size" || field == "opacity" || field == "blend";
    if (!known) {
        err = "ERR FIELD";
        return false;
    }
    if (field == "color") {
        if (!valid_color(value)) {
            err = "ERR COLOR";
            return false;
        }
        return true;
    }
    if (field == "brush") {
        bool brush = value == "PENCIL" || value == "AIRBRUSH" ||
                     value == "MARKER" || value == "SPRAY";
        if (!brush) {
            err = "ERR VALUE";
            return false;
        }
        return true;
    }
    if (field == "blend") {
        bool blend = value == "NORMAL" || value == "MULTIPLY" ||
                     value == "SCREEN" || value == "OVERLAY";
        if (!blend) {
            err = "ERR VALUE";
            return false;
        }
        return true;
    }
    int low = 0;
    int high = 10000;
    if (field == "layer") {
        high = 31;
    } else if (field == "w" || field == "h") {
        low = 1;
    } else if (field == "size") {
        low = 1;
        high = 200;
    } else if (field == "opacity") {
        high = 100;
    }
    int parsed = 0;
    if (!int_in(value, low, high, parsed, err)) {
        return false;
    }
    value = std::to_string(parsed);
    return true;
}

bool parse_filter_layer(const std::string &token, int &layer, std::string &err) {
    if (token == "ALL") {
        layer = -1;
        return true;
    }
    return int_in(token, 0, 31, layer, err);
}

bool parse_filter_blend(const std::string &token, std::string &blend, std::string &err) {
    if (token == "ALL") {
        blend = "ALL";
        return true;
    }
    if (token != "NORMAL" && token != "MULTIPLY" &&
        token != "SCREEN" && token != "OVERLAY") {
        err = "ERR VALUE";
        return false;
    }
    blend = token;
    return true;
}

}
}
