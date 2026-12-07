#include "common.hpp"

using namespace std;
namespace engine {

namespace {
bool evaluate(i64 value, const string& op, i64 wanted) {
    if (op == "LT") return value < wanted;
    if (op == "LE") return value <= wanted;
    if (op == "EQ") return value == wanted;
    if (op == "NE") return value != wanted;
    if (op == "GE") return value >= wanted;
    return value > wanted;
}

bool valid_operator(const string& op) {
    return op == "LT" || op == "LE" || op == "EQ" || op == "NE" || op == "GE" || op == "GT";
}
}

vector<string> srch_filter(Engine& engine, const vector<string>& tokens) {
    if (tokens.size() != 5) {
        return {"ERR ARGS"};
    }
    if (!lex_is_id(tokens[1])) {
        return {"ERR ID"};
    }
    Dataset* dataset = reg_get(engine.registry, tokens[1]);
    if (dataset == nullptr) {
        return {"ERR NO_DATASET"};
    }
    i64 column = 0;
    i64 wanted = 0;
    const char* code = lex_unsigned(tokens[2], 1, dataset->ncols, column);
    if (code != nullptr) {
        return {"ERR " + string(code)};
    }
    code = lex_signed(tokens[4], kMinCell, kMaxCell, wanted);
    if (code != nullptr) {
        return {"ERR " + string(code)};
    }
    const string op = lex_upper(tokens[3]);
    if (!valid_operator(op)) {
        return {"ERR OP"};
    }
    size_t index = static_cast<size_t>(column - 1);
    vector<string> lines;
    vector<string> matches;
    for (const auto& entry : dataset->rows) {
        if (evaluate(entry.second[index], op, wanted)) {
            matches.push_back(entry.first);
            lines.push_back("ROW " + entry.first + " " + dom_encode_row(entry.second));
        }
    }
    lines.insert(lines.begin(), "FILTER " + dataset->ident + " col=" +
                  to_string(column) + " matches=" + to_string(matches.size()));
    return lines;
}

vector<string> srch_compare(Engine& engine, const vector<string>& tokens) {
    if (tokens.size() != 3) {
        return {"ERR ARGS"};
    }
    if (!lex_is_id(tokens[1]) || !lex_is_id(tokens[2])) {
        return {"ERR ID"};
    }
    Dataset* left = reg_get(engine.registry, tokens[1]);
    Dataset* right = reg_get(engine.registry, tokens[2]);
    if (left == nullptr || right == nullptr) {
        return {"ERR NO_DATASET"};
    }
    if (left->ncols != right->ncols) {
        return {"ERR SHAPE"};
    }
    vector<string> common;
    for (const auto& entry : left->rows) {
        if (right->rows.find(entry.first) != right->rows.end()) {
            common.push_back(entry.first);
        }
    }
    const size_t onlyLeft = left->rows.size() - common.size();
    const size_t onlyRight = right->rows.size() - common.size();
    i64 total = 0;
    vector<pair<i64, i64>> columns;
    for (int index = 0; index < left->ncols; index += 1) {
        i64 diffs = 0;
        i64 maxDelta = 0;
        for (const string& rowId : common) {
            const i64 delta = llabs(left->rows.at(rowId)[static_cast<size_t>(index)] -
                                    right->rows.at(rowId)[static_cast<size_t>(index)]);
            if (delta != 0) {
                diffs += 1;
            }
            if (delta > maxDelta) {
                maxDelta = delta;
            }
        }
        total += diffs;
        columns.emplace_back(diffs, maxDelta);
    }
    vector<string> lines;
    lines.push_back("CMP " + left->ident + " " + right->ident + " cols=" +
                    to_string(left->ncols) + " common=" + to_string(common.size()) +
                    " only_left=" + to_string(onlyLeft) + " only_right=" +
                    to_string(onlyRight) + " diffs=" + to_string(total));
    for (size_t index = 0; index < columns.size(); index += 1) {
        lines.push_back("COL " + to_string(index + 1) + " diffs=" +
                        to_string(columns[index].first) + " maxdelta=" +
                        to_string(columns[index].second));
    }
    return lines;
}

}
