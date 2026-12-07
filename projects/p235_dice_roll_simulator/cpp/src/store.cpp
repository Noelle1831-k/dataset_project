#include "app.hpp"

State newState() {
    State st;
    st.ready = false;
    st.dice = 0;
    st.sides = 0;
    st.seed = 0;
    st.rng = 1;
    st.nextId = 1;
    st.undos = 0;
    st.actionSeq = 0;
    return st;
}

void resetState(State &st, int dice, int sides, int seed) {
    st.ready = true;
    st.dice = dice;
    st.sides = sides;
    st.seed = seed;
    st.rng = (seed == 0) ? 1 : seed;
    st.rolls.clear();
    st.nextId = 1;
    st.history.clear();
    st.actions.clear();
    st.undos = 0;
    st.actionSeq = 0;
}

int nextValue(State &st) {
    st.rng = (st.rng * RNG_MULTIPLIER) % RNG_MODULUS;
    int face = static_cast<int>(st.rng % st.sides) + 1;
    return face;
}

int findRoll(const State &st, int rid) {
    int idx = 0;
    while (idx < static_cast<int>(st.rolls.size())) {
        if (st.rolls[idx].id == rid) {
            return idx;
        }
        idx += 1;
    }
    return -1;
}

Snapshot cloneState(const State &st) {
    Snapshot snap;
    snap.rolls = st.rolls;
    snap.nextId = st.nextId;
    snap.rng = st.rng;
    snap.actionLen = static_cast<int>(st.actions.size());
    snap.actionSeq = st.actionSeq;
    return snap;
}

void restoreState(State &st, const Snapshot &snap) {
    st.rolls = snap.rolls;
    st.nextId = snap.nextId;
    st.rng = snap.rng;
    st.actions.resize(snap.actionLen);
    st.actionSeq = snap.actionSeq;
}
