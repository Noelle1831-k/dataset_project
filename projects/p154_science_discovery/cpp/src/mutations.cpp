#include "app.hpp"

void cmd_add_exp(Store &st, History &h, const std::vector<std::string> &parts,
                 std::vector<std::string> &out) {
    if (parts.size() != 5) {
        out.push_back("ERR BAD_ARG");
        return;
    }
    long long eid = 0;
    if (!parse_positive(parts[1], eid) || eid > 2147483647LL) {
        out.push_back("ERR BAD_ARG");
        return;
    }
    if (!valid_field(parts[2])) {
        out.push_back("ERR BAD_ARG");
        return;
    }
    long long budget = 0;
    long long difficulty = 0;
    if (!parse_nonneg(parts[3], budget) || !parse_positive(parts[4], difficulty)) {
        out.push_back("ERR BAD_ARG");
        return;
    }
    if (budget > MAX_BUDGET || difficulty < 1 || difficulty > 10) {
        out.push_back("ERR RANGE");
        return;
    }
    const char *err = store_add_exp(st, (int)eid, parts[2], budget, (int)difficulty);
    if (err != NULL) {
        out.push_back(std::string("ERR ") + err);
        return;
    }
    HistEntry he;
    he.kind = 0;
    he.eid = (int)eid;
    he.tid = 0;
    he.prev = 0;
    history_push(h, he);
    out.push_back("OK EXP " + std::to_string(eid));
}

void cmd_add_trial(Store &st, History &h, const std::vector<std::string> &parts,
                   std::vector<std::string> &out) {
    if (parts.size() != 5) {
        out.push_back("ERR BAD_ARG");
        return;
    }
    long long eid = 0;
    long long tid = 0;
    if (!parse_positive(parts[1], eid) || !parse_positive(parts[2], tid)) {
        out.push_back("ERR BAD_ARG");
        return;
    }
    if (eid > 2147483647LL || tid > 2147483647LL) {
        out.push_back("ERR BAD_ARG");
        return;
    }
    long long cost = 0;
    long long score = 0;
    if (!parse_nonneg(parts[3], cost) || !parse_nonneg(parts[4], score)) {
        out.push_back("ERR BAD_ARG");
        return;
    }
    if (score > 10000) {
        out.push_back("ERR RANGE");
        return;
    }
    if (store_get_exp(st, (int)eid) == NULL) {
        out.push_back("ERR NO_EXP");
        return;
    }
    const char *err = store_add_trial(st, (int)tid, (int)eid, cost, score);
    if (err != NULL) {
        out.push_back(std::string("ERR ") + err);
        return;
    }
    HistEntry he;
    he.kind = 1;
    he.eid = (int)eid;
    he.tid = (int)tid;
    he.prev = 0;
    history_push(h, he);
    Experiment *e = store_get_exp(st, (int)eid);
    out.push_back("OK TRIAL " + std::to_string(tid) + " EXP " + std::to_string(eid) +
                  " REMAIN " + std::to_string(e->budget - e->spent));
}

void cmd_set_state(Store &st, History &h, const std::vector<std::string> &parts,
                   std::vector<std::string> &out) {
    if (parts.size() != 3) {
        out.push_back("ERR BAD_ARG");
        return;
    }
    long long eid = 0;
    if (!parse_positive(parts[1], eid) || eid > 2147483647LL) {
        out.push_back("ERR BAD_ARG");
        return;
    }
    Experiment *e = store_get_exp(st, (int)eid);
    if (e == NULL) {
        out.push_back("ERR NO_EXP");
        return;
    }
    int want = parse_state(parts[2]);
    if (want < 0) {
        out.push_back("ERR BAD_ARG");
        return;
    }
    if (e->state == want) {
        out.push_back("OK STATE " + std::to_string(eid) + " " + parts[2]);
        return;
    }
    if (e->state == 2) {
        out.push_back("ERR STATE");
        return;
    }
    if (want == 2 && e->state == 0) {
        out.push_back("ERR STATE");
        return;
    }
    int prev = e->state;
    e->state = want;
    HistEntry he;
    he.kind = 2;
    he.eid = (int)eid;
    he.tid = 0;
    he.prev = prev;
    history_push(h, he);
    out.push_back("OK STATE " + std::to_string(eid) + " " + parts[2]);
}

void cmd_reset(Store &st, History &h, std::vector<std::string> &out) {
    store_reset(st);
    history_clear(h);
    out.push_back("OK RESET");
}
