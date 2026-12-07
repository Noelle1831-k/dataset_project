#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool allOf(const string& text, size_t from, bool allowDash) {
    for (size_t i = from; i < text.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(text[i]);
        if (isalnum(ch)) continue;
        if (text[i] == '_') continue;
        if (allowDash && text[i] == '-') continue;
        return false;
    }
    return true;
}

}  // namespace

vector<string> engine::tokenize(const string& line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) tokens.push_back(token);
    return tokens;
}

bool engine::validId(const string& text) {
    if (text.empty() || text.size() > 24) return false;
    return allOf(text, 0, false);
}

bool engine::validName(const string& text) {
    if (text.size() < 2 || text.size() > 24) return false;
    if (!isalpha(static_cast<unsigned char>(text[0]))) return false;
    return allOf(text, 1, true);
}

bool engine::validSymptom(const string& text) {
    if (text.size() < 2 || text.size() > 12) return false;
    for (size_t i = 0; i < text.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(text[i]);
        if (i == 0) {
            if (ch < 'a' || ch > 'z') return false;
        } else if (!islower(ch) && !isdigit(ch) && text[i] != '_') {
            return false;
        }
    }
    return true;
}

Status engine::decodeBound(const string& text, i64 low, i64 high, i64& out) {
    if (text.empty()) return Status::Value;
    size_t start = 0;
    i64 sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        sign = text[0] == '-' ? -1 : 1;
        start = 1;
    }
    if (start == text.size()) return Status::Value;
    i64 value = 0;
    for (size_t i = start; i < text.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(text[i]);
        if (!isdigit(ch)) return Status::Value;
        value = value * 10 + static_cast<i64>(ch - '0');
        if (value > 1000000000LL) value = 1000000001LL;
    }
    value *= sign;
    if (value < low || value > high) return Status::Value;
    out = value;
    return Status::Ok;
}

Status engine::decodeSymptoms(const string& text, vector<string>& out) {
    if (text.empty()) return Status::Syntax;
    vector<string> parts;
    size_t start = 0;
    while (true) {
        size_t comma = text.find(',', start);
        if (comma == string::npos) {
            parts.push_back(text.substr(start));
            break;
        }
        parts.push_back(text.substr(start, comma - start));
        start = comma + 1;
    }
    if (parts.size() > 8) return Status::Syntax;
    vector<string> found;
    for (size_t i = 0; i < parts.size(); ++i) {
        if (!validSymptom(parts[i])) return Status::Syntax;
        if (find(found.begin(), found.end(), parts[i]) == found.end()) {
            found.push_back(parts[i]);
        }
    }
    sort(found.begin(), found.end());
    out = found;
    return Status::Ok;
}

Status engine::decodeFields(const vector<string>& tokens,
                            vector<pair<string, string>>& out) {
    if (tokens.empty()) return Status::Syntax;
    vector<pair<string, string>> fields;
    for (size_t i = 0; i < tokens.size(); ++i) {
        size_t eq = tokens[i].find('=');
        if (eq == string::npos) return Status::BadField;
        string key = tokens[i].substr(0, eq);
        if (key != "acuity" && key != "weight" && key != "symptoms") {
            return Status::BadField;
        }
        for (size_t j = 0; j < fields.size(); ++j) {
            if (fields[j].first == key) return Status::BadField;
        }
        fields.push_back(make_pair(key, tokens[i].substr(eq + 1)));
    }
    out = fields;
    return Status::Ok;
}
