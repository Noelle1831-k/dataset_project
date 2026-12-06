#include "app.hpp"

const char *error_text(ErrorCode code) {
    if (code == ERR_SYNTAX_CODE) {
        return "ERR SYNTAX";
    }
    if (code == ERR_ARG_CODE) {
        return "ERR ARG";
    }
    if (code == ERR_RANGE_CODE) {
        return "ERR RANGE";
    }
    return "";
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_int(const std::string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
        if (text.size() == 1) {
            return false;
        }
    }
    for (std::size_t index = start; index < text.size(); ++index) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
    }
    value = std::strtoll(text.c_str(), NULL, 10);
    return true;
}

bool parse_uint(const std::string &text, long long &value) {
    long long parsed = 0;
    if (!parse_int(text, parsed)) {
        return false;
    }
    if (parsed < 0) {
        return false;
    }
    value = parsed;
    return true;
}

bool valid_name(const std::string &text) {
    if (text.empty() || static_cast<int>(text.size()) > MAX_NAME) {
        return false;
    }
    for (std::size_t index = 0; index < text.size(); ++index) {
        char ch = text[index];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (alpha || digit) {
            continue;
        }
        if (ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool valid_tier(const std::string &text) {
    return text == "A" || text == "B" || text == "C";
}

bool valid_field(const std::string &text) {
    return text == "name" || text == "tier" || text == "score" || text == "spend";
}

bool in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

ErrorCode parse_add(const std::vector<std::string> &tokens, Vendor &out) {
    if (tokens.size() != 6) {
        return ERR_SYNTAX_CODE;
    }
    long long id = 0;
    long long score = 0;
    long long spend = 0;
    if (!parse_uint(tokens[1], id) || !parse_uint(tokens[4], score) ||
        !parse_uint(tokens[5], spend)) {
        return ERR_ARG_CODE;
    }
    if (!valid_name(tokens[2]) || !valid_tier(tokens[3])) {
        return ERR_ARG_CODE;
    }
    if (!in_range(id, 1, MAX_ID) || !in_range(score, 0, MAX_SCORE) ||
        !in_range(spend, 0, MAX_SPEND)) {
        return ERR_RANGE_CODE;
    }
    out.id = static_cast<int>(id);
    out.name = tokens[2];
    out.tier = tokens[3];
    out.score = static_cast<int>(score);
    out.spend = spend;
    return ERR_NONE;
}

ErrorCode parse_update(const std::vector<std::string> &tokens, UpdateArgs &out) {
    if (tokens.size() != 4) {
        return ERR_SYNTAX_CODE;
    }
    long long id = 0;
    if (!parse_uint(tokens[1], id) || !valid_field(tokens[2])) {
        return ERR_ARG_CODE;
    }
    if (!in_range(id, 1, MAX_ID)) {
        return ERR_RANGE_CODE;
    }
    out.id = static_cast<int>(id);
    out.field = tokens[2];
    out.text = tokens[3];
    out.number = 0;
    out.numeric = false;
    if (out.field == "name") {
        if (!valid_name(out.text)) {
            return ERR_ARG_CODE;
        }
        return ERR_NONE;
    }
    if (out.field == "tier") {
        if (!valid_tier(out.text)) {
            return ERR_ARG_CODE;
        }
        return ERR_NONE;
    }
    long long number = 0;
    if (!parse_uint(out.text, number)) {
        return ERR_ARG_CODE;
    }
    long long limit = out.field == "score" ? MAX_SCORE : MAX_SPEND;
    if (!in_range(number, 0, limit)) {
        return ERR_RANGE_CODE;
    }
    out.number = number;
    out.numeric = true;
    return ERR_NONE;
}

ErrorCode parse_review(const std::vector<std::string> &tokens, int &id, int &delta) {
    if (tokens.size() != 3) {
        return ERR_SYNTAX_CODE;
    }
    long long vid = 0;
    long long step = 0;
    if (!parse_uint(tokens[1], vid) || !parse_int(tokens[2], step)) {
        return ERR_ARG_CODE;
    }
    if (!in_range(vid, 1, MAX_ID) || !in_range(step, -MAX_DELTA, MAX_DELTA)) {
        return ERR_RANGE_CODE;
    }
    id = static_cast<int>(vid);
    delta = static_cast<int>(step);
    return ERR_NONE;
}

ErrorCode parse_id(const std::string &text, int &id) {
    long long vid = 0;
    if (!parse_uint(text, vid)) {
        return ERR_ARG_CODE;
    }
    if (!in_range(vid, 1, MAX_ID)) {
        return ERR_RANGE_CODE;
    }
    id = static_cast<int>(vid);
    return ERR_NONE;
}

ErrorCode parse_top(const std::vector<std::string> &tokens, TopArgs &out) {
    if (tokens.size() != 2 && tokens.size() != 3) {
        return ERR_SYNTAX_CODE;
    }
    long long limit = 0;
    if (!parse_uint(tokens[1], limit)) {
        return ERR_ARG_CODE;
    }
    if (!in_range(limit, 1, MAX_ID)) {
        return ERR_RANGE_CODE;
    }
    out.limit = static_cast<int>(limit);
    out.tier = "";
    out.filtered = false;
    if (tokens.size() == 3) {
        if (!valid_tier(tokens[2])) {
            return ERR_ARG_CODE;
        }
        out.tier = tokens[2];
        out.filtered = true;
    }
    return ERR_NONE;
}

ErrorCode parse_list(const std::vector<std::string> &tokens, std::string &tier) {
    if (tokens.size() != 2) {
        return ERR_SYNTAX_CODE;
    }
    if (!valid_tier(tokens[1])) {
        return ERR_ARG_CODE;
    }
    tier = tokens[1];
    return ERR_NONE;
}

ErrorCode parse_alerts(const std::vector<std::string> &tokens) {
    if (tokens.size() != 1) {
        return ERR_SYNTAX_CODE;
    }
    return ERR_NONE;
}
