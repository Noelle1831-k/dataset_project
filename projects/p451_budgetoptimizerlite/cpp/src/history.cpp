#include "app.hpp"

std::string undo(Store &st, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR SYNTAX";
    }
    int steps = 0;
    std::string code = parse_count_tok(tokens[1], MAX_STEPS, steps);
    if (!code.empty()) {
        return "ERR " + code;
    }
    int applied = 0;
    while (applied < steps) {
        Record rec;
        if (!st.pop_history(rec)) {
            break;
        }
        if (rec.op == 0) {
            Entry dropped;
            st.remove_entry(rec.eid, dropped);
        } else if (rec.op == 1) {
            st.insert(rec.prev);
        } else if (rec.op == 2) {
            Entry *target = st.find(rec.eid);
            if (target != NULL) {
                target->kind = rec.prev.kind;
                target->amount = rec.prev.amount;
                target->cat = rec.prev.cat;
                target->goal = rec.prev.goal;
                target->prio = rec.prev.prio;
                st.seq += 1;
            }
        }
        applied += 1;
    }
    char buf[64];
    std::snprintf(buf, sizeof(buf), "OK UNDO %d %d", applied, st.count());
    return std::string(buf);
}

int pending(const Store &st) {
    return static_cast<int>(st.history.size());
}
