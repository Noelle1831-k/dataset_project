#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Repository& repository, Journal& journal)
    : repository_(repository), journal_(journal) {}

Status engine::OperationEngine::define(const vector<string>& tokens,
                                       vector<string>& out) {
    set<string> allowed = {"id", "category", "from", "to", "factor", "offset"};
    map<string, string> pairs;
    Status status = lex_pairs(tokens, allowed, pairs);
    if (status != Status::Ok) {
        return status;
    }
    status = lex_required(pairs, {"id", "category", "from", "to", "factor", "offset"}, {});
    if (status != Status::Ok) {
        return status;
    }
    string id, category, from, to;
    i64 factor = 0, offset = 0;
    if (lex_name(pairs["id"], id) != Status::Ok ||
        lex_name(pairs["category"], category) != Status::Ok ||
        lex_name(pairs["from"], from) != Status::Ok ||
        lex_name(pairs["to"], to) != Status::Ok) {
        return Status::BadName;
    }
    if (lex_int(pairs["factor"], 1, MAX_INT, factor) != Status::Ok ||
        lex_int(pairs["offset"], -MAX_INT, MAX_INT, offset) != Status::Ok) {
        return Status::BadInt;
    }
    if (registry_find(repository_, id) != nullptr) {
        return Status::Duplicate;
    }
    Record record;
    if (dom_create(id, category, from, to, factor, offset, record) != Status::Ok) {
        return Status::BadInt;
    }
    journal_capture(journal_, repository_, "DEFINE");
    registry_add(repository_, record);
    out.push_back("OK DEFINED id=" + id);
    return Status::Ok;
}

Status engine::OperationEngine::update(const vector<string>& tokens,
                                       vector<string>& out) {
    set<string> allowed = {"id", "factor", "offset"};
    map<string, string> pairs;
    Status status = lex_pairs(tokens, allowed, pairs);
    if (status != Status::Ok) {
        return status;
    }
    status = lex_required(pairs, {"id"}, {"factor", "offset"});
    if (status != Status::Ok) {
        return status;
    }
    const bool has_factor = pairs.count("factor") != 0;
    const bool has_offset = pairs.count("offset") != 0;
    if (!has_factor && !has_offset) {
        return Status::BadSyntax;
    }
    string id;
    if (lex_name(pairs["id"], id) != Status::Ok) {
        return Status::BadName;
    }
    i64 factor = 0, offset = 0;
    if ((has_factor && lex_int(pairs["factor"], 1, MAX_INT, factor) != Status::Ok) ||
        (has_offset && lex_int(pairs["offset"], -MAX_INT, MAX_INT, offset) != Status::Ok)) {
        return Status::BadInt;
    }
    Record* record = registry_find(repository_, id);
    if (record == nullptr) {
        return Status::NotFound;
    }
    Record candidate = *record;
    if (dom_update(candidate, has_factor, factor, has_offset, offset) != Status::Ok) {
        return Status::BadInt;
    }
    journal_capture(journal_, repository_, "UPDATE");
    dom_update(*record, has_factor, factor, has_offset, offset);
    out.push_back("OK UPDATED id=" + id + " factor=" + to_string(record->factor) +
                  " offset=" + to_string(record->offset));
    return Status::Ok;
}

Status engine::OperationEngine::remove(const vector<string>& tokens,
                                       vector<string>& out) {
    map<string, string> pairs;
    Status status = lex_pairs(tokens, {"id"}, pairs);
    if (status != Status::Ok) {
        return status;
    }
    status = lex_required(pairs, {"id"}, {});
    if (status != Status::Ok) {
        return status;
    }
    string id;
    if (lex_name(pairs["id"], id) != Status::Ok) {
        return Status::BadName;
    }
    if (registry_find(repository_, id) == nullptr) {
        return Status::NotFound;
    }
    journal_capture(journal_, repository_, "REMOVE");
    registry_remove(repository_, id);
    out.push_back("OK REMOVED id=" + id);
    return Status::Ok;
}

Status engine::OperationEngine::convert(const vector<string>& tokens,
                                        vector<string>& out) {
    map<string, string> pairs;
    Status status = lex_pairs(tokens, {"id", "value"}, pairs);
    if (status != Status::Ok) {
        return status;
    }
    status = lex_required(pairs, {"id", "value"}, {});
    if (status != Status::Ok) {
        return status;
    }
    string id;
    if (lex_name(pairs["id"], id) != Status::Ok) {
        return Status::BadName;
    }
    i64 value = 0;
    if (lex_quantity(pairs["value"], value) != Status::Ok) {
        return Status::BadInt;
    }
    Record* record = registry_find(repository_, id);
    if (record == nullptr) {
        return Status::NotFound;
    }
    const i64 result = dom_convert(*record, value);
    journal_capture(journal_, repository_, "CONVERT");
    ++record->uses;
    out.push_back("RESULT id=" + id + " value=" + to_string(value) +
                  " out=" + to_string(result) + " from=" + record->from +
                  " to=" + record->to);
    return Status::Ok;
}

Status engine::ops_define(OperationEngine& engine,
                          const vector<string>& tokens, vector<string>& out) {
    return engine.define(tokens, out);
}

Status engine::ops_update(OperationEngine& engine,
                          const vector<string>& tokens, vector<string>& out) {
    return engine.update(tokens, out);
}

Status engine::ops_remove(OperationEngine& engine,
                          const vector<string>& tokens, vector<string>& out) {
    return engine.remove(tokens, out);
}

Status engine::ops_convert(OperationEngine& engine,
                           const vector<string>& tokens, vector<string>& out) {
    return engine.convert(tokens, out);
}
