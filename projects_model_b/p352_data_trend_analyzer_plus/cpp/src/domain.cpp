#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

bool engine::valid_token(const string &text, size_t maximum) {
    if (text.empty() || text.size() > maximum) {
        return false;
    }
    for (char ch : text) {
        const bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        const bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool engine::valid_id(const string &text) {
    return valid_token(text, MAX_ID);
}

bool engine::make_series(const string &id, const string &label, Series &out) {
    if (!valid_token(id, MAX_ID) || !valid_token(label, MAX_LABEL)) {
        return false;
    }
    out.id = id;
    out.label = label;
    out.values.clear();
    return true;
}

bool engine::append_value(Series &series, i64 value) {
    if (series.values.size() >= static_cast<size_t>(MAX_POINTS)) {
        return false;
    }
    series.values.push_back(value);
    return true;
}
