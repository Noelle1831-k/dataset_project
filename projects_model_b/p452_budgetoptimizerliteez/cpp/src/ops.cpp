#include "common.hpp"

using namespace std;
using namespace engine;

Reply engine::ops_create(Engine &engine, const vector<string> &tokens) {
    map<string, string> args;
    Status code = Status::Ok;
    if (!lex_parse_args(tokens, {"id", "cat", "limit"}, args, code) ||
            !lex_require(args, {"id", "cat", "limit"}, code)) {
        return error_reply(code);
    }
    string ident;
    string category;
    i64 limit = 0;
    if (!lex_parse_id(args["id"], ident, code) ||
            !lex_parse_category(args["cat"], category, code) ||
            !lex_parse_uint(args["limit"], kMaxLimit, limit, code)) {
        return error_reply(code);
    }
    if (limit <= 0) {
        return error_reply(Status::BadArg);
    }
    Budget budget{ident, category, limit, 0, true};
    if (!reg_add(engine.repo, budget)) {
        return error_reply(Status::Exists);
    }
    jrn_record(engine.journal, JournalKind::Create, ident);
    Budget *stored = reg_get(engine.repo, ident);
    i64 bp = dom_usage_bp(*stored);
    return Reply{true, {"OK CREATE id=" + ident + " limit=" + to_string(limit) +
                        " usage_bp=" + to_string(bp) + " status=" +
                        dom_state_name(dom_state_for(bp))}};
}

Reply engine::ops_spend(Engine &engine, const vector<string> &tokens) {
    map<string, string> args;
    Status code = Status::Ok;
    if (!lex_parse_args(tokens, {"id", "amount"}, args, code) ||
            !lex_require(args, {"id", "amount"}, code)) {
        return error_reply(code);
    }
    string ident;
    i64 amount = 0;
    if (!lex_parse_id(args["id"], ident, code) ||
            !lex_parse_uint(args["amount"], kMaxAmount, amount, code)) {
        return error_reply(code);
    }
    if (amount <= 0) {
        return error_reply(Status::BadArg);
    }
    Budget *budget = reg_get(engine.repo, ident);
    if (budget == nullptr || !budget->active) {
        return error_reply(Status::NotFound);
    }
    budget->spent += amount;
    jrn_record(engine.journal, JournalKind::Spend, ident, amount);
    i64 bp = dom_usage_bp(*budget);
    return Reply{true, {"OK SPEND id=" + ident + " spent=" + to_string(budget->spent) +
                        " usage_bp=" + to_string(bp) + " status=" +
                        dom_state_name(dom_state_for(bp))}};
}

Reply engine::ops_update(Engine &engine, const vector<string> &tokens) {
    map<string, string> args;
    Status code = Status::Ok;
    if (!lex_parse_args(tokens, {"id", "limit"}, args, code) ||
            !lex_require(args, {"id", "limit"}, code)) {
        return error_reply(code);
    }
    string ident;
    i64 limit = 0;
    if (!lex_parse_id(args["id"], ident, code) ||
            !lex_parse_uint(args["limit"], kMaxLimit, limit, code)) {
        return error_reply(code);
    }
    if (limit <= 0) {
        return error_reply(Status::BadArg);
    }
    Budget *budget = reg_get(engine.repo, ident);
    if (budget == nullptr || !budget->active) {
        return error_reply(Status::NotFound);
    }
    i64 old_limit = budget->limit;
    budget->limit = limit;
    jrn_record(engine.journal, JournalKind::Update, ident, old_limit);
    i64 bp = dom_usage_bp(*budget);
    return Reply{true, {"OK UPDATE id=" + ident + " limit=" + to_string(limit) +
                        " spent=" + to_string(budget->spent) + " usage_bp=" +
                        to_string(bp) + " status=" +
                        dom_state_name(dom_state_for(bp))}};
}

Reply engine::ops_remove(Engine &engine, const vector<string> &tokens) {
    map<string, string> args;
    Status code = Status::Ok;
    if (!lex_parse_args(tokens, {"id"}, args, code) ||
            !lex_require(args, {"id"}, code)) {
        return error_reply(code);
    }
    string ident;
    if (!lex_parse_id(args["id"], ident, code)) {
        return error_reply(code);
    }
    Budget *budget = reg_get(engine.repo, ident);
    if (budget == nullptr || !budget->active) {
        return error_reply(Status::NotFound);
    }
    Budget snapshot = *budget;
    reg_mark_removed(engine.repo, ident);
    jrn_record(engine.journal, JournalKind::Remove, ident, 0, &snapshot);
    return Reply{true, {"OK REMOVE id=" + ident + " removed=" +
                        to_string(reg_removed_count(engine.repo))}};
}

Reply engine::ops_rollback(Engine &engine, const vector<string> &tokens) {
    map<string, string> args;
    Status code = Status::Ok;
    if (!lex_parse_args(tokens, {"n"}, args, code)) {
        return error_reply(code);
    }
    string text = args.find("n") == args.end() ? "1" : args["n"];
    i64 count = 0;
    if (!lex_parse_uint(text, 1000, count, code)) {
        return error_reply(code);
    }
    if (!jrn_rollback(engine.repo, engine.journal, count, code)) {
        return error_reply(code);
    }
    return Reply{true, {"OK ROLLBACK undone=" + to_string(count) + " journal=" +
                        to_string(static_cast<i64>(jrn_remaining(engine.journal)))}};
}
