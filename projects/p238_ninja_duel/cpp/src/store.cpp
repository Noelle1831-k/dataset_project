#include "app.hpp"

namespace duel {

const char *stance_name(int stance) {
    if (stance == ST_WIND) {
        return "wind";
    }
    if (stance == ST_WATER) {
        return "water";
    }
    if (stance == ST_FIRE) {
        return "fire";
    }
    return "shadow";
}

int stance_from_token(const std::string &tok) {
    for (int s = 0; s < 4; s += 1) {
        if (tok == stance_name(s)) {
            return s;
        }
    }
    return -1;
}

int stance_bonus(int stance) {
    if (stance == ST_FIRE) {
        return 3;
    }
    if (stance == ST_WIND) {
        return 1;
    }
    if (stance == ST_SHADOW) {
        return 2;
    }
    return 0;
}

int stance_score(int stance) {
    if (stance == ST_FIRE) {
        return 30;
    }
    if (stance == ST_WIND) {
        return 20;
    }
    if (stance == ST_SHADOW) {
        return 25;
    }
    return 10;
}

void init_duels(Store &st, int count) {
    st.duels = count;
    st.ninjas.clear();
    st.seq = 1;
    st.strikes = 0;
    st.dmg_sum = 0;
}

Ninja *find_ninja(Store &st, const std::string &nid) {
    std::map<std::string, Ninja>::iterator it = st.ninjas.find(nid);
    if (it == st.ninjas.end()) {
        return NULL;
    }
    return &it->second;
}

void add_ninja(Store &st, const Ninja &n) {
    st.ninjas[n.nid] = n;
    st.seq += 1;
}

Snapshot snapshot(const Store &st) {
    Snapshot snap;
    snap.ninjas = st.ninjas;
    snap.seq = st.seq;
    snap.strikes = st.strikes;
    snap.dmg_sum = st.dmg_sum;
    snap.duels = st.duels;
    return snap;
}

void restore(Store &st, const Snapshot &snap) {
    st.ninjas = snap.ninjas;
    st.seq = snap.seq;
    st.strikes = snap.strikes;
    st.dmg_sum = snap.dmg_sum;
    st.duels = snap.duels;
}

int count_ninjas(const Store &st) {
    return (int)st.ninjas.size();
}

}
