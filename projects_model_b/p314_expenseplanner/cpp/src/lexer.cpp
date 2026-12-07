#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::lexTokenize(const string& line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool engine::lexParseInteger(const string& text, i64& out) {
    if (text.empty()) {
        return false;
    }
    bool negative = text[0] == '-';
    size_t start = negative ? 1 : 0;
    if (start >= text.size() || text.size() - start > 12) {
        return false;
    }
    i64 value = 0;
    for (size_t index = start; index < text.size(); ++index) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
        value = value * 10 + (text[index] - '0');
    }
    out = negative ? -value : value;
    return true;
}

bool engine::lexValidPeriod(const string& text) {
    if (text.size() != 7 || text[4] != '-') {
        return false;
    }
    for (size_t index = 0; index < text.size(); ++index) {
        if (index != 4 && (text[index] < '0' || text[index] > '9')) {
            return false;
        }
    }
    int year = stoi(text.substr(0, 4));
    int month = stoi(text.substr(5, 2));
    return year >= 2000 && year <= 2100 && month >= 1 && month <= 12;
}

bool engine::lexNormalizeCategory(const string& text, string& out) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    char first = text[0];
    if (!((first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z'))) {
        return false;
    }
    out.clear();
    for (char ch : text) {
        bool digit = ch >= '0' && ch <= '9';
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        if (!digit && !lower && !upper && ch != '_' && ch != '-') {
            return false;
        }
        out.push_back(upper ? static_cast<char>(ch + 32) : ch);
    }
    return true;
}

bool engine::lexInRange(i64 value, i64 low, i64 high) {
    return low <= value && value <= high;
}

bool engine::lexParseFilterOptions(const vector<string>& tokens,
                                   FilterOptions& options, string& bad) {
    set<string> seen;
    set<string> allowed = {"category", "min", "max", "sort", "order", "limit"};
    for (const string& token : tokens) {
        size_t split = token.find('=');
        if (split == string::npos) {
            bad = "SYNTAX";
            return false;
        }
        string key = token.substr(0, split);
        string value = token.substr(split + 1);
        if (key.empty()) {
            bad = "SYNTAX";
            return false;
        }
        if (allowed.count(key) == 0 || seen.count(key) > 0 || value.empty()) {
            bad = key;
            return false;
        }
        seen.insert(key);
        if (key == "category") {
            string category;
            if (!lexNormalizeCategory(value, category)) {
                bad = "category";
                return false;
            }
            options.hasCategory = true;
            options.category = category;
        } else if (key == "min" || key == "max" || key == "limit") {
            i64 number = 0;
            if (!lexParseInteger(value, number)) {
                bad = key;
                return false;
            }
            if (key == "min") {
                options.hasMin = true;
                options.min = number;
            } else if (key == "max") {
                options.hasMax = true;
                options.max = number;
            } else {
                options.hasLimit = true;
                options.limit = number;
            }
        } else if (key == "sort") {
            if (value != "id" && value != "amount" && value != "day") {
                bad = "sort";
                return false;
            }
            options.sort = value;
        } else {
            if (value != "asc" && value != "desc") {
                bad = "order";
                return false;
            }
            options.order = value;
        }
    }
    return true;
}
