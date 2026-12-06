#include "app.hpp"

bool parse_integer(const std::string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
        negative = text[0] == '-';
    }
    if (start == text.size()) {
        return false;
    }
    long long result = 0;
    for (std::size_t index = start; index < text.size(); index += 1) {
        char digit = text[index];
        if (digit < '0' || digit > '9') {
            return false;
        }
        if (result > 1000000000000LL) {
            return false;
        }
        result = result * 10 + (digit - '0');
    }
    value = negative ? -result : result;
    return true;
}

std::string uppercase(const std::string &text) {
    std::string result = text;
    for (std::size_t index = 0; index < result.size(); index += 1) {
        if (result[index] >= 'a' && result[index] <= 'z') {
            result[index] = static_cast<char>(result[index] - 32);
        }
    }
    return result;
}

const std::vector<std::string> &category_order() {
    static const std::vector<std::string> names = {"MALWARE", "PHISH", "FIREWALL", "INTRUSION"};
    return names;
}

int category_weight(const std::string &category) {
    if (category == "MALWARE") {
        return 5;
    }
    if (category == "PHISH") {
        return 4;
    }
    if (category == "FIREWALL") {
        return 3;
    }
    return 2;
}

bool parse_category(const std::string &text, bool allow_all, std::string &out) {
    std::string upper = uppercase(text);
    if (allow_all && upper == "ALL") {
        out = upper;
        return true;
    }
    for (const std::string &name : category_order()) {
        if (upper == name) {
            out = name;
            return true;
        }
    }
    return false;
}

bool parse_source(const std::string &text) {
    if (text.size() < 1 || text.size() > 32) {
        return false;
    }
    for (std::size_t index = 0; index < text.size(); index += 1) {
        char value = text[index];
        bool letter = (value >= 'A' && value <= 'Z') || (value >= 'a' && value <= 'z');
        bool digit = value >= '0' && value <= '9';
        bool mark = value == '.' || value == '_' || value == '-';
        if (!letter && !digit && !mark) {
            return false;
        }
    }
    return true;
}

RecordParse parse_record(const std::vector<std::string> &args) {
    RecordParse result;
    if (args.size() != 4) {
        result.error = "ARGS";
        return result;
    }
    long long record_id = 0;
    long long severity = 0;
    if (!parse_integer(args[0], record_id) || !parse_integer(args[1], severity)) {
        result.error = "TYPE";
        return result;
    }
    if (record_id < 1 || record_id > 1000000 || severity < 1 || severity > 100) {
        result.error = "RANGE";
        return result;
    }
    if (!parse_category(args[2], false, result.record.category)) {
        result.error = "CAT";
        return result;
    }
    if (!parse_source(args[3])) {
        result.error = "SRC";
        return result;
    }
    result.record.id = static_cast<int>(record_id);
    result.record.severity = static_cast<int>(severity);
    result.record.source = args[3];
    result.ok = true;
    return result;
}

IdParse parse_id(const std::vector<std::string> &args) {
    IdParse result;
    if (args.size() != 1) {
        result.error = "ARGS";
        return result;
    }
    long long value = 0;
    if (!parse_integer(args[0], value)) {
        result.error = "TYPE";
        return result;
    }
    if (value < 1 || value > 1000000) {
        result.error = "RANGE";
        return result;
    }
    result.value = static_cast<int>(value);
    result.ok = true;
    return result;
}

ListParse parse_list(const std::vector<std::string> &args) {
    ListParse result;
    if (args.size() != 3) {
        result.error = "ARGS";
        return result;
    }
    if (!parse_category(args[0], true, result.category)) {
        result.error = "CAT";
        return result;
    }
    long long low = 0;
    long long high = 0;
    if (!parse_integer(args[1], low) || !parse_integer(args[2], high)) {
        result.error = "TYPE";
        return result;
    }
    if (low < 0 || high > 100 || low > high) {
        result.error = "RANGE";
        return result;
    }
    result.low = static_cast<int>(low);
    result.high = static_cast<int>(high);
    result.ok = true;
    return result;
}

NumberParse parse_limit(const std::vector<std::string> &args, int maximum) {
    NumberParse result;
    if (args.size() != 1) {
        result.error = "ARGS";
        return result;
    }
    long long value = 0;
    if (!parse_integer(args[0], value)) {
        result.error = "TYPE";
        return result;
    }
    if (value < 1 || value > maximum) {
        result.error = "RANGE";
        return result;
    }
    result.value = static_cast<int>(value);
    result.ok = true;
    return result;
}

NumberParse parse_capacity(const std::vector<std::string> &args) {
    NumberParse result;
    if (args.size() != 1) {
        result.error = "ARGS";
        return result;
    }
    long long value = 0;
    if (!parse_integer(args[0], value)) {
        result.error = "TYPE";
        return result;
    }
    if (value < 0 || value > 500) {
        result.error = "RANGE";
        return result;
    }
    result.value = static_cast<int>(value);
    result.ok = true;
    return result;
}
