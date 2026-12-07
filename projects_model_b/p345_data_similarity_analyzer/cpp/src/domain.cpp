#include "common.hpp"
using namespace std;
namespace engine {
bool NormalizeTokens(const vector<string>& raw, vector<string>& clean) {
    if (raw.empty() || static_cast<int>(raw.size()) > kMaxTokens) {
        return false;
    }
    for (const string& token : raw) {
        if (!ValidName(token, kTokenMax)) {
            return false;
        }
        clean.push_back(token);
    }
    sort(clean.begin(), clean.end());
    clean.erase(unique(clean.begin(), clean.end()), clean.end());
    return !clean.empty();
}
bool BuildDataset(const string& name, const vector<string>& raw, Dataset& out) {
    if (!ValidName(name, 16)) {
        return false;
    }
    vector<string> tokens;
    if (!NormalizeTokens(raw, tokens)) {
        return false;
    }
    out.name = name;
    out.tokens = tokens;
    return true;
}
i64 IntersectionSize(const Dataset& left, const Dataset& right) {
    i64 count = 0;
    for (const string& token : right.tokens) {
        if (find(left.tokens.begin(), left.tokens.end(), token) != left.tokens.end()) {
            count += 1;
        }
    }
    return count;
}
int DatasetSize(const Dataset& dataset) {
    return static_cast<int>(dataset.tokens.size());
}
string TokenCsv(const Dataset& dataset) {
    string joined;
    for (size_t i = 0; i < dataset.tokens.size(); ++i) {
        if (i > 0) {
            joined += ",";
        }
        joined += dataset.tokens[i];
    }
    return joined;
}
}
