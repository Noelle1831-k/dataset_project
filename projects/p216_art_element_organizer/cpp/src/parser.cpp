#include "app.hpp"

using namespace std;

AssetFields::AssetFields() : ok(false), weight(0) {}

vector<string> Tokenize(const string &line) {
    vector<string> tokens;
    istringstream input(line);
    string token;
    while (input >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool ParseInteger(const string &token, long long &value) {
    if (token.empty()) {
        return false;
    }
    size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start == token.size()) {
        return false;
    }
    for (size_t index = start; index < token.size(); ++index) {
        if (token[index] < '0' || token[index] > '9') {
            return false;
        }
    }
    errno = 0;
    char *end = NULL;
    long long parsed = strtoll(token.c_str(), &end, 10);
    if (errno == ERANGE || end == token.c_str()) {
        return false;
    }
    value = parsed;
    return true;
}

bool ValidIdentifier(const string &token, int limit) {
    if (token.empty() || static_cast<int>(token.size()) > limit) {
        return false;
    }
    for (char character : token) {
        bool digit = character >= '0' && character <= '9';
        bool upper = character >= 'A' && character <= 'Z';
        bool lower = character >= 'a' && character <= 'z';
        bool separator = character == '_' || character == '-';
        if (!(digit || upper || lower || separator)) {
            return false;
        }
    }
    return true;
}

bool ParseTags(const string &raw, vector<string> &tags, string &error) {
    tags.clear();
    if (raw == "-") {
        return true;
    }
    vector<string> parts;
    size_t start = 0;
    while (true) {
        size_t comma = raw.find(',', start);
        if (comma == string::npos) {
            parts.push_back(raw.substr(start));
            break;
        }
        parts.push_back(raw.substr(start, comma - start));
        start = comma + 1;
    }
    if (static_cast<int>(parts.size()) > MAX_TAGS) {
        error = "RANGE";
        return false;
    }
    for (const string &part : parts) {
        if (!ValidIdentifier(part, MAX_LABEL_LEN)) {
            error = "INPUT";
            return false;
        }
        for (const string &existing : tags) {
            if (existing == part) {
                error = "DUP_TAG";
                return false;
            }
        }
        tags.push_back(part);
    }
    return true;
}

AssetFields ParseAssetFields(const vector<string> &tokens, int weight_index) {
    AssetFields result;
    if (tokens.size() != 4) {
        result.error = "ARGS";
        return result;
    }
    string weight_raw = tokens[2];
    result.asset_id = tokens[0];
    result.category = tokens[1];
    if (weight_index != 1) {
        weight_raw = tokens[1];
        result.category = tokens[2];
    }
    if (!ValidIdentifier(result.asset_id, MAX_ID_LEN)) {
        result.error = "INPUT";
        return result;
    }
    if (!ValidIdentifier(result.category, MAX_LABEL_LEN)) {
        result.error = "INPUT";
        return result;
    }
    long long parsed = 0;
    if (!ParseInteger(weight_raw, parsed)) {
        result.error = "WEIGHT";
        return result;
    }
    if (parsed < 0 || parsed > MAX_WEIGHT) {
        result.error = "RANGE";
        return result;
    }
    result.weight = static_cast<int>(parsed);
    if (!ParseTags(tokens[3], result.tags, result.error)) {
        return result;
    }
    result.ok = true;
    return result;
}
