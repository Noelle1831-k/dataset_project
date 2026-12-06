#include "app.hpp"

const char *const STATE_NAMES[3] = {"OPEN", "LOCKED", "ARCHIVED"};

void store_init(Store &st) {
    st.exp_seq = 0;
    store_reset(st);
}

void store_reset(Store &st) {
    st.exps.clear();
    st.trials.clear();
    st.exp_index.clear();
    st.trial_index.clear();
    st.exp_seq = 0;
}

Experiment *store_get_exp(Store &st, int eid) {
    std::map<int, size_t>::iterator it = st.exp_index.find(eid);
    if (it == st.exp_index.end()) {
        return NULL;
    }
    Experiment &e = st.exps[it->second];
    if (!e.alive) {
        return NULL;
    }
    return &e;
}

const char *store_add_exp(Store &st, int eid, const std::string &field,
                          long long budget, int difficulty) {
    if (st.exp_index.find(eid) != st.exp_index.end()) {
        return "DUP_ID";
    }
    if ((int)st.exps.size() >= MAX_EXP) {
        return "CAPACITY";
    }
    Experiment e;
    e.eid = eid;
    e.field = field;
    e.budget = budget;
    e.spent = 0;
    e.yield_sum = 0;
    e.difficulty = difficulty;
    e.trial_count = 0;
    e.state = 0;
    e.alive = true;
    st.exp_seq += 1;
    st.exp_index[eid] = st.exps.size();
    st.exps.push_back(e);
    return NULL;
}

const char *store_add_trial(Store &st, int tid, int eid, long long cost, long long score) {
    if (st.trial_index.find(tid) != st.trial_index.end()) {
        return "DUP_ID";
    }
    if ((int)st.trials.size() >= MAX_TRIALS) {
        return "CAPACITY";
    }
    Experiment *e = store_get_exp(st, eid);
    if (e == NULL) {
        return "NO_EXP";
    }
    if (e->state != 0) {
        return "STATE";
    }
    if (e->spent + cost > e->budget) {
        return "OVER_BUDGET";
    }
    Trial t;
    t.tid = tid;
    t.eid = eid;
    t.cost = cost;
    t.score = score;
    t.alive = true;
    st.trial_index[tid] = st.trials.size();
    st.trials.push_back(t);
    e->trial_count += 1;
    e->spent += cost;
    e->yield_sum += score;
    return NULL;
}

bool store_remove_exp(Store &st, int eid) {
    Experiment *e = store_get_exp(st, eid);
    if (e == NULL) {
        return false;
    }
    for (size_t i = 0; i < st.trials.size(); i++) {
        Trial &t = st.trials[i];
        if (t.alive && t.eid == eid) {
            t.alive = false;
            st.trial_index.erase(t.tid);
        }
    }
    e->alive = false;
    st.exp_index.erase(eid);
    return true;
}

bool store_remove_trial(Store &st, int tid) {
    std::map<int, size_t>::iterator it = st.trial_index.find(tid);
    if (it == st.trial_index.end()) {
        return false;
    }
    Trial &t = st.trials[it->second];
    if (!t.alive) {
        return false;
    }
    Experiment *e = store_get_exp(st, t.eid);
    if (e != NULL) {
        e->trial_count -= 1;
        e->spent -= t.cost;
        e->yield_sum -= t.score;
    }
    t.alive = false;
    st.trial_index.erase(it);
    return true;
}
