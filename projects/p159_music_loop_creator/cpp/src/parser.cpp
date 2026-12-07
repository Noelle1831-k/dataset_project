#include "app.hpp"

std::vector<std::string> split_line(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (char ch : line) {
        if (std::isspace(static_cast<unsigned char>(ch))) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

std::string lower_copy(const std::string &text) {
    std::string out = text;
    for (std::size_t i = 0; i < out.size(); ++i) {
        out[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(out[i])));
    }
    return out;
}

std::string upper_copy(const std::string &text) {
    std::string out = text;
    for (std::size_t i = 0; i < out.size(); ++i) {
        out[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(out[i])));
    }
    return out;
}

bool parse_int_token(const std::string &token, int lo, int hi, int &out) {
    if (token.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start >= token.size()) {
        return false;
    }
    for (std::size_t i = start; i < token.size(); ++i) {
        if (token[i] < '0' || token[i] > '9') {
            return false;
        }
    }
    long value = std::strtol(token.c_str(), nullptr, 10);
    if (value < lo || value > hi) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool valid_id(const std::string &token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (char ch : token) {
        if (!std::isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool valid_instrument(const std::string &token) {
    std::string lowered = lower_copy(token);
    return lowered == "drum" || lowered == "bass" || lowered == "keys" ||
           lowered == "lead" || lowered == "pad";
}

bool parse_pattern(const std::string &token, int &beats_out) {
    int steps = 0;
    int beats = 0;
    std::size_t start = 0;
    while (true) {
        std::size_t comma = token.find(',', start);
        std::string part = comma == std::string::npos
            ? token.substr(start)
            : token.substr(start, comma - start);
        std::size_t colon = part.find(':');
        if (colon == std::string::npos || part.find(':', colon + 1) != std::string::npos) {
            return false;
        }
        int pitch = 0;
        int length = 0;
        if (!parse_int_token(part.substr(0, colon), 0, 127, pitch)) {
            return false;
        }
        if (!parse_int_token(part.substr(colon + 1), 1, 8, length)) {
            return false;
        }
        steps += 1;
        beats += length;
        if (comma == std::string::npos) {
            break;
        }
        start = comma + 1;
    }
    if (steps < 1 || steps > 32 || beats > 256) {
        return false;
    }
    beats_out = beats;
    return true;
}

bool parse_active(const std::string &token, int &out) {
    return parse_int_token(token, 0, 1, out);
}
