#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const char *LANGS[] = {"c", "cpp", "go", "java", "js", "py", "rs", "sql"};
const char *SORTS[] = {"score", "id", "size"};
const char *ORDERS[] = {"asc", "desc"};
const int LANG_COUNT = 8;
const int SORT_COUNT = 3;
const int ORDER_COUNT = 2;

bool id_char(char ch) {
    const bool lower = ch >= 'a' && ch <= 'z';
    const bool digit = ch >= '0' && ch <= '9';
    return lower || digit || ch == '_' || ch == '-';
}

template <typename T, int N> bool listed(const string &value, const T (&table)[N], int limit) {
    for (int index = 0; index < limit; ++index) {
        if (value == table[index]) {
            return true;
        }
    }
    return false;
}

} // namespace

namespace engine {

std::string Snippet::stamp() const {
    return sid + "|" + lang + "|" + to_string(score) + "|" + to_string(size) + "|" + dom_join(tags);
}

std::string Snippet::rank_row() const {
    return sid + "|" + to_string(score) + "|" + lang;
}

bool dom_is_id(const std::string &value) {
    if (value.empty() || static_cast<int>(value.size()) > ID_LEN_MAX) {
        return false;
    }
    for (size_t index = 0; index < value.size(); ++index) {
        if (!id_char(value[index])) {
            return false;
        }
    }
    return true;
}

bool dom_is_tag(const std::string &value) {
    if (value.empty() || static_cast<int>(value.size()) > TAG_LEN_MAX) {
        return false;
    }
    for (size_t index = 0; index < value.size(); ++index) {
        if (!id_char(value[index])) {
            return false;
        }
    }
    return true;
}

bool dom_is_lang(const std::string &value) { return listed(value, LANGS, LANG_COUNT); }

bool dom_is_sort(const std::string &value) { return listed(value, SORTS, SORT_COUNT); }

bool dom_is_order(const std::string &value) { return listed(value, ORDERS, ORDER_COUNT); }

bool dom_tags(const std::string &raw, std::vector<std::string> &tags) {
    tags.clear();
    if (raw.empty()) {
        return false;
    }
    vector<string> parts;
    string current;
    for (size_t index = 0; index < raw.size(); ++index) {
        if (raw[index] == ',') {
            parts.push_back(current);
            current.clear();
        } else {
            current.push_back(raw[index]);
        }
    }
    parts.push_back(current);
    if (static_cast<int>(parts.size()) > TAGS_MAX) {
        return false;
    }
    for (const string &part : parts) {
        if (!dom_is_tag(part)) {
            return false;
        }
        if (find(tags.begin(), tags.end(), part) != tags.end()) {
            return false;
        }
        tags.push_back(part);
    }
    sort(tags.begin(), tags.end());
    return true;
}

std::string dom_join(const std::vector<std::string> &tags) {
    if (tags.empty()) {
        return "-";
    }
    string joined;
    for (size_t index = 0; index < tags.size(); ++index) {
        if (index > 0) {
            joined.push_back(',');
        }
        joined += tags[index];
    }
    return joined;
}

Snippet dom_restore(const Snippet &snapshot) { return snapshot; }

} // namespace engine
