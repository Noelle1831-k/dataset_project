#include "common.hpp"

using namespace std;
using namespace engine;

const Column *Dataset::column(const string &name) const {
    for (const Column &col : cols) {
        if (col.name == name) return &col;
    }
    return nullptr;
}

bool engine::parseSchema(const string &text, vector<Column> &columns) {
    const vector<string> parts = splitList(text);
    if (parts.empty() || static_cast<int>(parts.size()) > MAX_COLS) return false;
    columns.clear();
    for (const string &part : parts) {
        const size_t colon = part.find(':');
        if (colon == string::npos || part.find(':', colon + 1) != string::npos) return false;
        const string name = parseName(part.substr(0, colon), 12);
        const string kind = parseType(part.substr(colon + 1));
        if (name.empty() || kind.empty()) return false;
        for (const Column &existing : columns) {
            if (existing.name == name) return false;
        }
        columns.push_back(Column{name, kind});
    }
    return true;
}

string engine::canonicalCell(const string &token, const string &kind) {
    if (kind == "int") {
        i64 value = 0;
        if (!parseIntToken(token, value)) return "";
        return to_string(value);
    }
    if (kind == "bool") return parseBool(token);
    if (kind == "str") return validString(token) ? token : "";
    return "";
}

string engine::convertCell(const string &cell, const string &sourceKind,
                           const string &targetKind) {
    if (sourceKind == targetKind) return cell;
    if (targetKind == "int") {
        if (sourceKind == "bool") return cell == "true" ? "1" : "0";
        i64 value = 0;
        if (!parseIntToken(cell, value)) return "";
        return to_string(value);
    }
    if (targetKind == "bool") return parseBool(cell);
    if (targetKind == "str") {
        if (sourceKind == "bool") return cell;
        return validString(cell) ? cell : "";
    }
    return "";
}
