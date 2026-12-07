#include "app.hpp"

namespace parser {

void tok_split(const std::string &line, std::vector<std::string> &out) {
    out.clear();
    std::size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && std::isspace(static_cast<unsigned char>(line[pos])) != 0) {
            pos += 1;
        }
        if (pos >= line.size()) {
            break;
        }
        std::size_t start = pos;
        while (pos < line.size() && std::isspace(static_cast<unsigned char>(line[pos])) == 0) {
            pos += 1;
        }
        if (out.size() >= static_cast<std::size_t>(MAX_TOKENS)) {
            break;
        }
        out.push_back(line.substr(start, pos - start));
    }
}

bool parse_uint(const std::string &text, int &value) {
    if (text.empty() || text.size() > 9) {
        return false;
    }
    long long accum = 0;
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        accum = accum * 10 + static_cast<long long>(ch - '0');
    }
    value = static_cast<int>(accum);
    return true;
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

bool parse_deps(const std::string &text, int self_id, std::vector<int> &out) {
    out.clear();
    if (text == "-") {
        return true;
    }
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    while (start <= text.size()) {
        std::size_t comma = text.find(',', start);
        std::string piece = text.substr(start, comma == std::string::npos ? std::string::npos : comma - start);
        if (piece.empty()) {
            return false;
        }
        int dep = 0;
        if (!parse_uint(piece, dep)) {
            return false;
        }
        if (!in_range(dep, 1, MAX_ID) || dep == self_id) {
            return false;
        }
        for (std::size_t i = 0; i < out.size(); i += 1) {
            if (out[i] == dep) {
                return false;
            }
        }
        out.push_back(dep);
        if (out.size() > static_cast<std::size_t>(CAP_DEPS)) {
            return false;
        }
        if (comma == std::string::npos) {
            break;
        }
        start = comma + 1;
    }
    return true;
}

std::string format_deps(const std::vector<int> &deps) {
    if (deps.empty()) {
        return "-";
    }
    std::string text = "";
    for (std::size_t i = 0; i < deps.size(); i += 1) {
        if (i > 0) {
            text += ",";
        }
        text += std::to_string(deps[i]);
    }
    return text;
}

}
