#include "app.hpp"

static bool rank_order(const Experiment *a, const Experiment *b) {
    if (a->yield_sum != b->yield_sum) {
        return a->yield_sum > b->yield_sum;
    }
    if (a->trial_count != b->trial_count) {
        return a->trial_count > b->trial_count;
    }
    return a->eid < b->eid;
}

void cmd_top_exp(Store &st, const std::vector<std::string> &parts,
                 std::vector<std::string> &out) {
    if (parts.size() != 2) {
        out.push_back("ERR BAD_ARG");
        return;
    }
    long long k = 0;
    if (!parse_positive(parts[1], k)) {
        out.push_back("ERR BAD_ARG");
        return;
    }
    std::vector<Experiment *> eligible;
    for (size_t i = 0; i < st.exps.size(); i++) {
        Experiment &e = st.exps[i];
        if (e.alive && e.trial_count > 0) {
            eligible.push_back(&e);
        }
    }
    std::sort(eligible.begin(), eligible.end(), rank_order);
    long limit = k;
    if (limit > (long)eligible.size()) {
        limit = (long)eligible.size();
    }
    for (long pos = 1; pos <= limit; pos++) {
        Experiment *e = eligible[(size_t)(pos - 1)];
        out.push_back("RANK " + std::to_string(pos) + " " + std::to_string(e->eid) + " " +
                      std::to_string(e->yield_sum) + " " + std::to_string(e->trial_count));
    }
    out.push_back("END " + std::to_string(limit));
}
