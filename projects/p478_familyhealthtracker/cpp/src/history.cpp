#include "app.hpp"

namespace fh {

void push_history(Store &st, const HistoryEntry &entry) {
    st.history.push_back(entry);
    if (static_cast<int>(st.history.size()) > HISTORY_LIMIT) {
        st.history.erase(st.history.begin());
    }
}

static void remove_vital(Store &st, int seq) {
    int index = static_cast<int>(st.vitals.size()) - 1;
    while (index >= 0) {
        if (st.vitals[static_cast<std::size_t>(index)].seq == seq) {
            st.vitals.erase(st.vitals.begin() + index);
            return;
        }
        index -= 1;
    }
}

std::string undo_last(Store &st) {
    if (st.history.empty()) {
        return "ERR E_EMPTY";
    }
    HistoryEntry entry = st.history.back();
    st.history.pop_back();
    const std::string kind = entry.type;
    if (kind == "M_ADD") {
        st.members.erase(entry.mid);
    } else if (kind == "M_SET") {
        Member *current = find_member(st, entry.mid);
        if (current != nullptr) {
            current->name = entry.name;
            current->age = entry.old_age;
        }
    } else if (kind == "M_DEL") {
        st.members[entry.mid] = Member{entry.mid, entry.name, entry.age};
    } else if (kind == "V_ADD") {
        remove_vital(st, entry.seq);
    } else if (kind == "G_SET") {
        std::string key = goal_key(entry.mid, entry.kind);
        if (entry.had_old) {
            st.goals[key] = Goal{entry.mid, entry.kind,
                                 entry.old_target, entry.old_deadline};
        } else {
            st.goals.erase(key);
        }
    } else if (kind == "E_ADD") {
        st.events.erase(entry.eid);
    } else if (kind == "E_DONE") {
        Event *current = find_event(st, entry.eid);
        if (current != nullptr) {
            current->done = false;
            current->done_day = -1;
        }
    }
    return "OK UNDO " + kind;
}

}  // namespace fh
