#include "app.hpp"

using namespace std;

Play makePlay(const string &id, const string &name,
              long long points, long long risk, long long turn) {
    Play play;
    play.id = id;
    play.name = name;
    play.points = points;
    play.risk = risk;
    play.turn = turn;
    return play;
}

void storeReset(Store &st) {
    st.active = false;
    st.name = "";
    st.target = 0;
    st.maxTurns = 0;
    st.plays.clear();
    st.turnSeq = 0;
}

bool storeInit(Store &st, const string &name,
               long long target, long long maxTurns) {
    if (st.active) {
        return false;
    }
    st.active = true;
    st.name = name;
    st.target = target;
    st.maxTurns = maxTurns;
    st.plays.clear();
    st.turnSeq = 0;
    return true;
}

long long storeCount(const Store &st) {
    return (long long)st.plays.size();
}

long long storeFreeSlots(const Store &st) {
    return MAX_PLAYS - storeCount(st);
}

bool storeAtCapacity(const Store &st) {
    return storeCount(st) >= MAX_PLAYS;
}

long long storeIndexOf(const Store &st, const string &pid) {
    for (size_t i = 0; i < st.plays.size(); i += 1) {
        if (st.plays[i].id == pid) {
            return (long long)i;
        }
    }
    return -1;
}

bool storeHas(const Store &st, const string &pid) {
    return storeIndexOf(st, pid) >= 0;
}

long long storeNextTurn(Store &st) {
    st.turnSeq += 1;
    return st.turnSeq;
}

void storeInsert(Store &st, const Play &play) {
    size_t pos = st.plays.size();
    for (size_t i = 0; i < st.plays.size(); i += 1) {
        if (st.plays[i].turn > play.turn) {
            pos = i;
            break;
        }
    }
    st.plays.insert(st.plays.begin() + (long long)pos, play);
}

void storeRemoveAt(Store &st, long long idx) {
    if (idx < 0 || idx >= storeCount(st)) {
        return;
    }
    st.plays.erase(st.plays.begin() + idx);
}
