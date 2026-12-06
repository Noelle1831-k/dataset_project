#include "app.hpp"

namespace fh {

Store new_store() {
    return Store();
}

Member *find_member(Store &st, const std::string &mid) {
    auto it = st.members.find(mid);
    if (it == st.members.end()) {
        return nullptr;
    }
    return &it->second;
}

Event *find_event(Store &st, const std::string &eid) {
    auto it = st.events.find(eid);
    if (it == st.events.end()) {
        return nullptr;
    }
    return &it->second;
}

std::string goal_key(const std::string &mid, const std::string &kind) {
    return mid + "|" + kind;
}

Goal *find_goal(Store &st, const std::string &mid, const std::string &kind) {
    auto it = st.goals.find(goal_key(mid, kind));
    if (it == st.goals.end()) {
        return nullptr;
    }
    return &it->second;
}

bool latest_vital(Store &st, const std::string &mid, const std::string &kind, int &value) {
    bool found = false;
    for (std::size_t i = 0; i < st.vitals.size(); ++i) {
        const Vital &rec = st.vitals[i];
        if (rec.mid == mid && rec.kind == kind) {
            value = rec.value;
            found = true;
        }
    }
    return found;
}

int member_count(Store &st) {
    return static_cast<int>(st.members.size());
}

int vital_count(Store &st) {
    return static_cast<int>(st.vitals.size());
}

int goal_count(Store &st) {
    return static_cast<int>(st.goals.size());
}

int event_count(Store &st) {
    return static_cast<int>(st.events.size());
}

bool member_has_data(Store &st, const std::string &mid) {
    for (const Vital &rec : st.vitals) {
        if (rec.mid == mid) {
            return true;
        }
    }
    for (const auto &pair : st.goals) {
        if (pair.second.mid == mid) {
            return true;
        }
    }
    for (const auto &pair : st.events) {
        if (pair.second.mid == mid) {
            return true;
        }
    }
    return false;
}

int next_sequence(Store &st) {
    st.seq += 1;
    return st.seq;
}

std::vector<Member *> members_sorted(Store &st) {
    std::vector<Member *> list;
    for (auto &pair : st.members) {
        list.push_back(&pair.second);
    }
    std::sort(list.begin(), list.end(), [](Member *a, Member *b) {
        return a->id < b->id;
    });
    return list;
}

std::vector<Event *> all_events_sorted(Store &st) {
    std::vector<Event *> list;
    for (auto &pair : st.events) {
        list.push_back(&pair.second);
    }
    std::sort(list.begin(), list.end(), [](Event *a, Event *b) {
        if (a->day != b->day) {
            return a->day < b->day;
        }
        return a->eid < b->eid;
    });
    return list;
}

std::vector<Event *> events_for_member(Store &st, const std::string &mid) {
    std::vector<Event *> list;
    for (auto &pair : st.events) {
        if (pair.second.mid == mid) {
            list.push_back(&pair.second);
        }
    }
    std::sort(list.begin(), list.end(), [](Event *a, Event *b) {
        if (a->day != b->day) {
            return a->day < b->day;
        }
        return a->eid < b->eid;
    });
    return list;
}

}  // namespace fh
