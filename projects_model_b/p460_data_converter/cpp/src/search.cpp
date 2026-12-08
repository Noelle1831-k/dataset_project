#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
struct Predicate {
    string code;
    i64 number;
    string text;
    bool numeric;
};

Predicate decodePredicate(const Column &column, const string &op, const string &text) {
    const vector<string> ops = {"eq", "ne", "lt", "le", "gt", "ge"};
    if (find(ops.begin(), ops.end(), op) == ops.end()) return {"ERR ARG", 0, "", false};
    if (column.kind == "int") {
        i64 value = 0;
        if (!parseIntToken(text, value)) return {"ERR TYPE", 0, "", false};
        return {"OK", value, "", true};
    }
    if (op != "eq" && op != "ne") return {"ERR ARG", 0, "", false};
    if (column.kind == "bool") {
        const string value = parseBool(text);
        if (value.empty()) return {"ERR TYPE", 0, "", false};
        return {"OK", 0, value, false};
    }
    if (!validString(text)) return {"ERR TYPE", 0, "", false};
    return {"OK", 0, text, false};
}

bool cellMatches(const string &cell, const string &kind, const string &op,
                 const Predicate &wanted) {
    if (kind == "int") {
        i64 left = 0;
        parseIntToken(cell, left);
        const i64 right = wanted.number;
        if (op == "eq") return left == right;
        if (op == "ne") return left != right;
        if (op == "lt") return left < right;
        if (op == "le") return left <= right;
        if (op == "gt") return left > right;
        return left >= right;
    }
    return op == "eq" ? cell == wanted.text : cell != wanted.text;
}
}

QueryResult engine::filterRows(Registry &registry, const string &id,
                               const string &columnName, const string &op,
                               const string &text) {
    const Dataset *dataset = registry.get(id);
    if (dataset == nullptr) return {"ERR NOT_FOUND", {}};
    const Column *column = dataset->column(columnName);
    if (column == nullptr) return {"ERR NOT_FOUND", {}};
    const Predicate wanted = decodePredicate(*column, op, text);
    if (wanted.code != "OK") return {wanted.code, {}};
    int index = 0;
    for (size_t i = 0; i < dataset->cols.size(); ++i) {
        if (dataset->cols[i].name == column->name) {
            index = static_cast<int>(i);
            break;
        }
    }
    QueryResult answer{"", {}};
    for (size_t r = 0; r < dataset->rows.size(); ++r) {
        if (cellMatches(dataset->rows[r][static_cast<size_t>(index)], column->kind, op, wanted)) {
            string joined;
            for (size_t c = 0; c < dataset->rows[r].size(); ++c) {
                if (c > 0) joined += "|";
                joined += dataset->rows[r][c];
            }
            answer.rows.push_back("ROW row=" + to_string(r) + " data=" + joined);
        }
    }
    answer.summary = "OK FILTER id=" + id + " col=" + columnName
        + " matched=" + to_string(answer.rows.size());
    return answer;
}

QueryResult engine::rankRows(Registry &registry, const string &id,
                             const string &columnName, const string &kText) {
    const Dataset *dataset = registry.get(id);
    if (dataset == nullptr) return {"ERR NOT_FOUND", {}};
    const Column *column = dataset->column(columnName);
    if (column == nullptr) return {"ERR NOT_FOUND", {}};
    if (column->kind != "int") return {"ERR TYPE", {}};
    i64 k = 0;
    if (!parseIntToken(kText, k, 1, 1000)) return {"ERR ARG", {}};
    if (dataset->rows.empty()) return {"ERR EMPTY", {}};
    int index = 0;
    for (size_t i = 0; i < dataset->cols.size(); ++i) {
        if (dataset->cols[i].name == column->name) {
            index = static_cast<int>(i);
            break;
        }
    }
    struct Ranked {
        i64 value;
        size_t row;
    };
    vector<Ranked> ordered;
    for (size_t r = 0; r < dataset->rows.size(); ++r) {
        i64 value = 0;
        parseIntToken(dataset->rows[r][static_cast<size_t>(index)], value);
        ordered.push_back(Ranked{value, r});
    }
    sort(ordered.begin(), ordered.end(), [](const Ranked &a, const Ranked &b) {
        if (a.value != b.value) return a.value > b.value;
        return a.row < b.row;
    });
    const size_t shown = min(static_cast<size_t>(k), ordered.size());
    QueryResult answer{"", {}};
    for (size_t p = 0; p < shown; ++p) {
        const size_t row = ordered[p].row;
        answer.rows.push_back("RANK pos=" + to_string(p + 1) + " row=" + to_string(row)
            + " value=" + dataset->rows[row][static_cast<size_t>(index)]);
    }
    answer.summary = "OK RANK id=" + id + " col=" + columnName
        + " shown=" + to_string(answer.rows.size());
    return answer;
}
