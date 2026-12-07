#include "common.hpp"

using namespace std;
namespace engine {

namespace {
vector<string> fail(const char* code) {
    return {"ERR " + string(code)};
}

bool valid_ids(const vector<string>& tokens, const vector<size_t>& positions) {
    for (size_t position : positions) {
        if (!lex_is_id(tokens[position])) {
            return false;
        }
    }
    return true;
}
}

vector<string> ops_register(Engine& engine, const vector<string>& tokens) {
    if (tokens.size() != 3) {
        return fail("ARGS");
    }
    if (!valid_ids(tokens, {1})) {
        return fail("ID");
    }
    i64 width = 0;
    const char* code = lex_unsigned(tokens[2], kMinCols, kMaxCols, width);
    if (code != nullptr) {
        return fail(code);
    }
    if (reg_contains(engine.registry, tokens[1])) {
        return fail("EXISTS");
    }
    Dataset& dataset = reg_add(engine.registry, tokens[1], static_cast<int>(width));
    return {"OK REGISTER " + dataset.ident + " cols=" + to_string(dataset.ncols)};
}

vector<string> ops_upsert(Engine& engine, const vector<string>& tokens) {
    if (tokens.size() != 4) {
        return fail("ARGS");
    }
    if (!valid_ids(tokens, {1, 2})) {
        return fail("ID");
    }
    Dataset* dataset = reg_get(engine.registry, tokens[1]);
    if (dataset == nullptr) {
        return fail("NO_DATASET");
    }
    vector<i64> values;
    const char* code = lex_columns(tokens[3], dataset->ncols, values);
    if (code != nullptr) {
        return fail(code);
    }
    const string& rowId = tokens[2];
    const vector<i64>* old = dom_get_row(*dataset, rowId);
    string outcome;
    if (old != nullptr && dom_same_values(*old, values)) {
        outcome = "SAME";
    } else if (old == nullptr) {
        jrn_record(engine.journal, dataset->ident, rowId, false, {});
        dataset->rows[rowId] = values;
        outcome = "NEW";
    } else {
        jrn_record(engine.journal, dataset->ident, rowId, true, *old);
        dataset->rows[rowId] = values;
        outcome = "UPDATE";
    }
    return {"OK UPSERT " + dataset->ident + " " + rowId + " " + outcome};
}

vector<string> ops_remove(Engine& engine, const vector<string>& tokens) {
    if (tokens.size() != 3) {
        return fail("ARGS");
    }
    if (!valid_ids(tokens, {1, 2})) {
        return fail("ID");
    }
    Dataset* dataset = reg_get(engine.registry, tokens[1]);
    if (dataset == nullptr) {
        return fail("NO_DATASET");
    }
    const vector<i64>* old = dom_get_row(*dataset, tokens[2]);
    if (old == nullptr) {
        return fail("NO_ROW");
    }
    jrn_record(engine.journal, dataset->ident, tokens[2], true, *old);
    dataset->rows.erase(tokens[2]);
    return {"OK REMOVE " + dataset->ident + " " + tokens[2]};
}

vector<string> ops_rollback(Engine& engine, const vector<string>& tokens) {
    if (tokens.size() != 3) {
        return fail("ARGS");
    }
    if (!valid_ids(tokens, {1})) {
        return fail("ID");
    }
    Dataset* dataset = reg_get(engine.registry, tokens[1]);
    if (dataset == nullptr) {
        return fail("NO_DATASET");
    }
    i64 steps = 0;
    const char* code = lex_unsigned(tokens[2], 0, 10000, steps);
    if (code != nullptr) {
        return fail(code);
    }
    if (steps > 0 && jrn_count(engine.journal, dataset->ident) == 0) {
        return fail("EMPTY");
    }
    const size_t applied = jrn_undo(engine.journal, *dataset, static_cast<size_t>(steps));
    return {"OK ROLLBACK " + dataset->ident + " " + to_string(applied)};
}

}
