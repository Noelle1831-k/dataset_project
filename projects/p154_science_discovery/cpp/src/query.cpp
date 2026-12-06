#include "app.hpp"

static bool exp_order(const Experiment *a, const Experiment *b) {
    return a->eid < b->eid;
}

void cmd_list_exp(Store &st, const std::vector<std::string> &parts,
                  std::vector<std::string> &out) {
    if (parts.size() > 2) {
        out.push_back("ERR BAD_ARG");
        return;
    }
    std::string want = "";
    bool filtered = false;
    if (parts.size() == 2) {
        if (!valid_field(parts[1])) {
            out.push_back("ERR BAD_ARG");
            return;
        }
        want = parts[1];
        filtered = true;
    }
    std::vector<Experiment *> rows;
    for (size_t i = 0; i < st.exps.size(); i++) {
        Experiment &e = st.exps[i];
        if (!e.alive) {
            continue;
        }
        if (filtered && e.field != want) {
            continue;
        }
        rows.push_back(&e);
    }
    std::sort(rows.begin(), rows.end(), exp_order);
    for (size_t i = 0; i < rows.size(); i++) {
        Experiment *e = rows[i];
        out.push_back("EXP " + std::to_string(e->eid) + " " + e->field + " " +
                      std::to_string(e->budget) + " " + std::to_string(e->spent) + " " +
                      std::to_string(e->difficulty) + " " + STATE_NAMES[e->state] + " " +
                      std::to_string(e->trial_count));
    }
    out.push_back("END " + std::to_string((long long)rows.size()));
}
