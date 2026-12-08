#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> OperationEngine::define(const Fields &fields) {
    lex_require_exact(fields, {"suite", "kind", "cases", "coverage"});
    string sid = lex_id(lex_value(fields, "suite"));
    if (reg.has(sid)) fail(Status::BadArg);
    Suite suite = dom_create(sid, lex_value(fields, "kind"),
        lex_int(lex_value(fields, "cases"), 1, 100000),
        lex_int(lex_value(fields, "coverage"), 0, 10000));
    journal.record(reg.snapshot(), "DEFINE " + sid);
    reg.add(suite);
    return {"OK DEFINE " + sid + " total=" + to_string(reg.count())};
}

vector<string> OperationEngine::update(const Fields &fields) {
    lex_require_subset(fields, {"suite", "cases", "coverage"});
    if (!lex_has(fields, "suite") || fields.size() == 1) throw Error{"SYNTAX"};
    string sid = lex_id(lex_value(fields, "suite"));
    Suite *suite = reg.find_mutable(sid);
    if (suite == nullptr) fail(Status::NotFound);
    i64 cases_value = 0;
    i64 coverage_value = 0;
    i64 *cases_ptr = nullptr;
    i64 *coverage_ptr = nullptr;
    if (lex_has(fields, "cases")) {
        cases_value = lex_int(lex_value(fields, "cases"), 1, 100000);
        cases_ptr = &cases_value;
    }
    if (lex_has(fields, "coverage")) {
        coverage_value = lex_int(lex_value(fields, "coverage"), 0, 10000);
        coverage_ptr = &coverage_value;
    }
    journal.record(reg.snapshot(), "UPDATE " + sid);
    dom_update(*suite, cases_ptr, coverage_ptr);
    return {"OK UPDATE " + sid + " cases=" + to_string(suite->cases)
        + " coverage=" + to_string(suite->coverage)};
}

vector<string> OperationEngine::remove(const Fields &fields) {
    lex_require_exact(fields, {"suite"});
    string sid = lex_id(lex_value(fields, "suite"));
    if (!reg.has(sid)) fail(Status::NotFound);
    journal.record(reg.snapshot(), "REMOVE " + sid);
    reg.remove(sid);
    return {"OK REMOVE " + sid + " total=" + to_string(reg.count())};
}

vector<string> OperationEngine::rollback(const Fields &fields) {
    lex_require_exact(fields, {"steps"});
    i64 steps = lex_int(lex_value(fields, "steps"), 1, 64);
    if (journal.empty()) fail(Status::Empty);
    size_t actual = 0;
    vector<Suite> rows = journal.rewind(static_cast<size_t>(steps), actual);
    reg.restore(rows);
    return {"OK ROLLBACK steps=" + to_string(actual) + " total=" + to_string(reg.count())};
}
