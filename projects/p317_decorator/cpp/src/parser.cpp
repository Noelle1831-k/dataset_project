#include "app.hpp"

#include <sstream>

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> fields;
    std::istringstream input(line);
    std::string word;
    while (input >> word) {
        fields.push_back(word);
    }
    return fields;
}

bool is_ident(const std::string &text) {
    if (text.empty() || text.size() > 20) {
        return false;
    }
    for (char ch : text) {
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!(digit || upper || lower || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool is_color(const std::string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (char ch : text) {
        if (ch < 'a' || ch > 'z') {
            return false;
        }
    }
    return true;
}

bool is_kind(const std::string &text) {
    return text == "border" || text == "frame" || text == "ornament" || text == "pattern";
}

bool parse_int_bounded(const std::string &text, int low, int high, int &value) {
    if (text.empty()) {
        return false;
    }
    std::size_t pos = 0;
    int sign = 1;
    if (text[0] == '-' || text[0] == '+') {
        sign = text[0] == '-' ? -1 : 1;
        pos = 1;
    }
    if (pos >= text.size()) {
        return false;
    }
    long long number = 0;
    while (pos < text.size()) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        number = number * 10 + (ch - '0');
        if (number > 1000000000000LL) {
            return false;
        }
        pos += 1;
    }
    number *= sign;
    if (number < low || number > high) {
        return false;
    }
    value = static_cast<int>(number);
    return true;
}

static bool fail(Command &out, std::string &error, const std::string &code) {
    out.name.clear();
    error = code;
    return false;
}

static bool parse_query(const std::vector<std::string> &fields, Command &out, std::string &error) {
    if (fields.size() < 2) {
        return fail(out, error, "ARGS");
    }
    const std::string &sub = fields[1];
    if (sub == "list" && fields.size() == 2) {
        out.name = "QUERY";
        out.words = {"list"};
        return true;
    }
    if (sub == "stats" && fields.size() == 2) {
        out.name = "QUERY";
        out.words = {"stats"};
        return true;
    }
    if (sub == "find" && fields.size() == 3 && is_ident(fields[2])) {
        out.name = "QUERY";
        out.words = {"find", fields[2]};
        return true;
    }
    if (sub == "filter" && fields.size() == 4) {
        const std::string &field = fields[2];
        if (field != "kind" && field != "color" && field != "asset") {
            return fail(out, error, "FIELD");
        }
        out.name = "QUERY";
        out.words = {"filter", field, fields[3]};
        return true;
    }
    if (sub == "box" && fields.size() == 6) {
        int nums[4];
        for (int i = 0; i < 4; ++i) {
            if (!parse_int_bounded(fields[static_cast<std::size_t>(i + 2)], 0, 1000000, nums[i])) {
                return fail(out, error, "RANGE");
            }
        }
        if (nums[0] > nums[2] || nums[1] > nums[3]) {
            return fail(out, error, "RANGE");
        }
        out.name = "QUERY";
        out.words = {"box"};
        out.nums = {nums[0], nums[1], nums[2], nums[3]};
        return true;
    }
    if (sub == "top" && (fields.size() == 3 || fields.size() == 4)) {
        int amount = 0;
        if (!parse_int_bounded(fields[2], 1, 1000000, amount)) {
            return fail(out, error, "RANGE");
        }
        std::string kind;
        if (fields.size() == 4) {
            kind = fields[3];
            if (!is_kind(kind)) {
                return fail(out, error, "KIND");
            }
        }
        out.name = "QUERY";
        out.words = {"top", kind};
        out.nums = {amount};
        return true;
    }
    if (sub == "hist" && fields.size() == 3 && (fields[2] == "kind" || fields[2] == "color")) {
        out.name = "QUERY";
        out.words = {"hist", fields[2]};
        return true;
    }
    return fail(out, error, "ARGS");
}

bool parse_mutation(const std::vector<std::string> &fields, Command &out, std::string &error) {
    const std::string &name = fields[0];
    out.name = name;
    out.words.clear();
    out.nums.clear();
    if (name == "DEF") {
        if (fields.size() != 6) {
            return fail(out, error, "ARGS");
        }
        if (!is_ident(fields[1]) || !is_color(fields[5])) {
            return fail(out, error, "FORMAT");
        }
        if (!is_kind(fields[2])) {
            return fail(out, error, "KIND");
        }
        int width = 0;
        int height = 0;
        if (!parse_int_bounded(fields[3], 1, 1000, width) ||
            !parse_int_bounded(fields[4], 1, 1000, height)) {
            return fail(out, error, "RANGE");
        }
        out.words = {fields[1], fields[2], fields[5]};
        out.nums = {width, height};
        return true;
    }
    if (name == "ADD") {
        if (fields.size() != 6) {
            return fail(out, error, "ARGS");
        }
        if (!is_ident(fields[1]) || !is_ident(fields[2])) {
            return fail(out, error, "FORMAT");
        }
        int x = 0;
        int y = 0;
        int scale = 0;
        if (!parse_int_bounded(fields[3], 0, 1000000, x) ||
            !parse_int_bounded(fields[4], 0, 1000000, y) ||
            !parse_int_bounded(fields[5], 1, 10, scale)) {
            return fail(out, error, "RANGE");
        }
        out.words = {fields[1], fields[2]};
        out.nums = {x, y, scale};
        return true;
    }
    if (name == "MOVE") {
        if (fields.size() != 4) {
            return fail(out, error, "ARGS");
        }
        if (!is_ident(fields[1])) {
            return fail(out, error, "FORMAT");
        }
        int x = 0;
        int y = 0;
        if (!parse_int_bounded(fields[2], 0, 1000000, x) ||
            !parse_int_bounded(fields[3], 0, 1000000, y)) {
            return fail(out, error, "RANGE");
        }
        out.words = {fields[1]};
        out.nums = {x, y};
        return true;
    }
    if (name == "SCALE") {
        if (fields.size() != 3) {
            return fail(out, error, "ARGS");
        }
        if (!is_ident(fields[1])) {
            return fail(out, error, "FORMAT");
        }
        int scale = 0;
        if (!parse_int_bounded(fields[2], 1, 10, scale)) {
            return fail(out, error, "RANGE");
        }
        out.words = {fields[1]};
        out.nums = {scale};
        return true;
    }
    if (name == "DEL") {
        if (fields.size() != 2) {
            return fail(out, error, "ARGS");
        }
        if (!is_ident(fields[1])) {
            return fail(out, error, "FORMAT");
        }
        out.words = {fields[1]};
        return true;
    }
    if (name == "UNDO") {
        if (fields.size() != 2) {
            return fail(out, error, "ARGS");
        }
        int amount = 0;
        if (!parse_int_bounded(fields[1], 1, 1000000, amount)) {
            return fail(out, error, "RANGE");
        }
        out.nums = {amount};
        return true;
    }
    if (name == "QUERY") {
        return parse_query(fields, out, error);
    }
    return fail(out, error, "CMD");
}
