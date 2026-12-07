#include "common.hpp"

using namespace std;

namespace engine {
namespace {

void push(Engine &engine, const string &verb) {
    jrn_push(*engine.jrn, verb, reg_snapshot(*engine.reg));
}

}  // namespace

vector<string> ops_policy_lines(const string &category, i64 spent, i64 budget) {
    vector<string> lines;
    i64 util = utilization(spent, budget);
    lines.push_back("CATEGORY name=" + category + " spent=" + to_string(spent) +
                    " budget=" + to_string(budget) + " util=" + to_string(util) +
                    " status=" + status_for(spent, budget));
    string level = alert_level(util);
    if (!level.empty()) {
        lines.push_back("ALERT category=" + category + " level=" + level +
                        " util=" + to_string(util));
    }
    return lines;
}

void ops_register(Engine &engine, const vector<string> &tokens, vector<string> &out) {
    expect_arity(tokens, 5);
    i64 rid = decode_int(tokens[1], ID_MIN, ID_MAX, "BAD_ID");
    string category = decode_category(tokens[2]);
    i64 cents = decode_int(tokens[3], 0, AMOUNT_MAX, "BAD_AMOUNT");
    i64 day = decode_int(tokens[4], DAY_MIN, DAY_MAX, "BAD_DAY");
    if (reg_has(*engine.reg, rid)) {
        throw ProtocolError{"DUP_ID"};
    }
    push(engine, "REGISTER");
    if (!reg_insert(*engine.reg, make_expense(rid, category, cents, day))) {
        jrn_pop(*engine.jrn);
        throw ProtocolError{"FULL"};
    }
    out.push_back("OK REGISTERED id=" + to_string(rid) + " category=" + category +
                  " cents=" + to_string(cents) + " day=" + to_string(day) +
                  " count=" + to_string(engine.reg->records.size()));
}

void ops_update(Engine &engine, const vector<string> &tokens, vector<string> &out) {
    expect_arity(tokens, 5);
    i64 rid = decode_int(tokens[1], ID_MIN, ID_MAX, "BAD_ID");
    string category = decode_category(tokens[2]);
    i64 cents = decode_int(tokens[3], 0, AMOUNT_MAX, "BAD_AMOUNT");
    i64 day = decode_int(tokens[4], DAY_MIN, DAY_MAX, "BAD_DAY");
    if (!reg_has(*engine.reg, rid)) {
        throw ProtocolError{"NOT_FOUND"};
    }
    push(engine, "UPDATE");
    reg_replace(*engine.reg, rid, make_expense(rid, category, cents, day));
    out.push_back("OK UPDATED id=" + to_string(rid) + " category=" + category +
                  " cents=" + to_string(cents) + " day=" + to_string(day) +
                  " count=" + to_string(engine.reg->records.size()));
}

void ops_remove(Engine &engine, const vector<string> &tokens, vector<string> &out) {
    expect_arity(tokens, 2);
    i64 rid = decode_int(tokens[1], ID_MIN, ID_MAX, "BAD_ID");
    if (!reg_has(*engine.reg, rid)) {
        throw ProtocolError{"NOT_FOUND"};
    }
    push(engine, "REMOVE");
    reg_remove(*engine.reg, rid);
    out.push_back("OK REMOVED id=" + to_string(rid) + " count=" +
                  to_string(engine.reg->records.size()));
}

void ops_budget(Engine &engine, const vector<string> &tokens, vector<string> &out) {
    expect_arity(tokens, 3);
    string category = decode_category(tokens[1]);
    i64 cents = decode_int(tokens[2], 0, AMOUNT_MAX, "BAD_AMOUNT");
    push(engine, "BUDGET");
    if (!reg_set_budget(*engine.reg, category, cents)) {
        jrn_pop(*engine.jrn);
        throw ProtocolError{"FULL"};
    }
    out.push_back("OK BUDGET category=" + category + " cents=" + to_string(cents));
}

void ops_rollback(Engine &engine, const vector<string> &tokens, vector<string> &out) {
    expect_arity(tokens, 2);
    i64 n = decode_int(tokens[1], 1, MAX_JOURNAL, "JOURNAL_RANGE");
    Snapshot snap;
    if (!jrn_rollback(*engine.jrn, n, snap)) {
        throw ProtocolError{"EMPTY"};
    }
    reg_restore(*engine.reg, snap);
    out.push_back("OK ROLLBACK applied=" + to_string(n) + " journal=" +
                  to_string(jrn_size(*engine.jrn)));
}

}  // namespace engine
