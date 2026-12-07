#include "app.hpp"

#include <algorithm>
#include <sstream>

std::vector<std::string> split_words(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_identifier(const std::string &token, int low, int high, std::string &out) {
    if (static_cast<int>(token.size()) < low || static_cast<int>(token.size()) > high) {
        return false;
    }
    std::string value;
    for (char ch : token) {
        if (ch >= 'a' && ch <= 'z') {
            value.push_back(static_cast<char>(ch - 'a' + 'A'));
        } else if ((ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_') {
            value.push_back(ch);
        } else {
            return false;
        }
    }
    out = value;
    return true;
}

bool parse_integer(const std::string &token, int low, int high, int &out) {
    if (token.empty() || token.size() > 4) {
        return false;
    }
    int value = 0;
    for (char ch : token) {
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

const std::vector<std::string> &condition_names() {
    static const std::vector<std::string> names = {
        "POOR", "PLAYED", "GOOD", "EXCELLENT", "NEAR_MINT", "MINT"
    };
    return names;
}

int condition_score(const std::string &cond) {
    static const int scores[] = {10, 25, 40, 60, 80, 100};
    const std::vector<std::string> &names = condition_names();
    for (std::size_t index = 0; index < names.size(); index += 1) {
        if (names[index] == cond) {
            return scores[index];
        }
    }
    return -1;
}

bool parse_condition(const std::string &token, std::string &out) {
    std::string cond;
    if (!parse_identifier(token, 1, 10, cond)) {
        return false;
    }
    if (condition_score(cond) < 0) {
        return false;
    }
    out = cond;
    return true;
}

bool parse_tags(const std::string &arg, std::vector<std::string> &out, std::string &error) {
    if (arg == "-") {
        out.clear();
        return true;
    }
    std::vector<std::string> parts;
    std::size_t start = 0;
    while (start <= arg.size()) {
        std::size_t comma = arg.find(',', start);
        std::string part = comma == std::string::npos ? arg.substr(start) : arg.substr(start, comma - start);
        parts.push_back(part);
        if (comma == std::string::npos) {
            break;
        }
        start = comma + 1;
    }
    if (parts.size() > static_cast<std::size_t>(MAX_TAGS)) {
        error = "LIMIT";
        return false;
    }
    std::vector<std::string> tags;
    for (const std::string &part : parts) {
        std::string tag;
        if (!parse_identifier(part, 1, 10, tag)) {
            error = "ARG";
            return false;
        }
        if (std::find(tags.begin(), tags.end(), tag) != tags.end()) {
            error = "DUPLICATE";
            return false;
        }
        tags.push_back(tag);
    }
    std::sort(tags.begin(), tags.end());
    out = tags;
    return true;
}

bool parse_search_args(const std::vector<std::string> &args, SearchFilter &filter, std::string &error) {
    if (args.size() != 4) {
        error = "SYNTAX";
        return false;
    }
    filter = SearchFilter();
    if (args[0] != "*") {
        if (!parse_identifier(args[0], 1, 12, filter.folder)) {
            error = "ARG";
            return false;
        }
        filter.any_folder = false;
    }
    if (args[1] != "*") {
        if (!parse_identifier(args[1], 1, 10, filter.tag)) {
            error = "ARG";
            return false;
        }
        filter.any_tag = false;
    }
    if (args[2] != "*") {
        if (!parse_condition(args[2], filter.minimum)) {
            error = "DOMAIN";
            return false;
        }
        filter.any_condition = false;
    }
    if (!parse_integer(args[3], 0, 99, filter.min_qty)) {
        error = "ARG";
        return false;
    }
    return true;
}

bool parse_rank_args(const std::vector<std::string> &args, int &count, std::string &key, std::string &error) {
    if (args.size() != 2) {
        error = "SYNTAX";
        return false;
    }
    if (!parse_integer(args[0], 1, 64, count)) {
        error = "ARG";
        return false;
    }
    if (!parse_identifier(args[1], 1, 6, key)) {
        error = "DOMAIN";
        return false;
    }
    if (key != "VALUE" && key != "QTY" && key != "COND" && key != "NAME") {
        error = "DOMAIN";
        return false;
    }
    return true;
}

bool parse_update_args(const std::vector<std::string> &args, int &id, std::string &field,
                       std::string &value, std::string &error) {
    if (args.size() != 3) {
        error = "SYNTAX";
        return false;
    }
    if (!parse_integer(args[0], 1, 9999, id)) {
        error = "ARG";
        return false;
    }
    if (!parse_identifier(args[1], 1, 8, field)) {
        error = "DOMAIN";
        return false;
    }
    if (field != "QTY" && field != "COND" && field != "FOLDER" &&
        field != "NAME" && field != "TAG") {
        error = "DOMAIN";
        return false;
    }
    if (field == "QTY") {
        int qty = 0;
        if (!parse_integer(args[2], 0, 99, qty)) {
            error = "ARG";
            return false;
        }
        value = std::to_string(qty);
    } else if (field == "COND") {
        if (!parse_condition(args[2], value)) {
            error = "DOMAIN";
            return false;
        }
    } else if (field == "FOLDER") {
        if (!parse_identifier(args[2], 1, 12, value)) {
            error = "ARG";
            return false;
        }
    } else if (field == "NAME") {
        if (!parse_identifier(args[2], 1, 18, value)) {
            error = "ARG";
            return false;
        }
    } else {
        if (args[2].size() < 2 || (args[2][0] != '+' && args[2][0] != '-')) {
            error = "ARG";
            return false;
        }
        std::string tag;
        if (!parse_identifier(args[2].substr(1), 1, 10, tag)) {
            error = "ARG";
            return false;
        }
        value = std::string(1, args[2][0]) + tag;
    }
    return true;
}
