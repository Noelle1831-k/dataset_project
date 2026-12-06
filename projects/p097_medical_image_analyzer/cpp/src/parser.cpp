#include "app.hpp"
#include <sstream>

namespace app {

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> out;
    std::string cur;
    for (std::size_t i = 0; i < line.size(); i++) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
            if (!cur.empty()) {
                out.push_back(cur);
                cur.clear();
            }
        } else {
            cur.push_back(ch);
        }
    }
    if (!cur.empty()) {
        out.push_back(cur);
    }
    return out;
}

bool parse_int(const std::string &tok, int &out) {
    if (tok.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (tok[0] == '+' || tok[0] == '-') {
        start = 1;
    }
    if (start >= tok.size()) {
        return false;
    }
    long long value = 0;
    for (std::size_t i = start; i < tok.size(); i++) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            value = 1000000000LL;
        }
    }
    if (tok[0] == '-') {
        value = -value;
    }
    out = static_cast<int>(value);
    return true;
}

int clamp_value(int value, int low, int high) {
    if (value < low) {
        return low;
    } else if (value > high) {
        return high;
    }
    return value;
}

bool valid_modality(const std::string &tok) {
    for (int i = 0; i < 4; i++) {
        if (tok == MODALITIES[i]) {
            return true;
        }
    }
    return false;
}

bool valid_field(const std::string &tok) {
    return tok == "area" || tok == "contrast" || tok == "margin" || tok == "count";
}

std::string tier_of(int sev_bp) {
    if (sev_bp >= 8000) {
        return "CRITICAL";
    } else if (sev_bp >= 6000) {
        return "HIGH";
    } else if (sev_bp >= 4000) {
        return "MODERATE";
    } else if (sev_bp >= 2000) {
        return "LOW";
    }
    return "MINIMAL";
}

int severity_bp(int area, int contrast, int margin, int count) {
    long long base = static_cast<long long>(area) * 3 + static_cast<long long>(contrast) * 2
                     + static_cast<long long>(margin) * 4;
    long long unit = base / 10;
    long long scaled = unit;
    if (count > 1) {
        scaled = unit * count;
    }
    if (scaled > BP_MAX) {
        scaled = BP_MAX;
    }
    if (scaled < 0) {
        scaled = 0;
    }
    return static_cast<int>(scaled);
}

int is_malignant(int area, int contrast, int margin) {
    if (contrast >= 7000 && margin <= 2500 && area >= 500) {
        return 1;
    }
    return 0;
}

}  // namespace app
