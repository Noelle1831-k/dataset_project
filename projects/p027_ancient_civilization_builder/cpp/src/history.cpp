#include "app.hpp"

using namespace std;

static Snapshot take_snapshot(const State &st) {
  Snapshot snap;
  snap.turn = st.turn;
  snap.gold = st.gold;
  snap.food = st.food;
  snap.faith = st.faith;
  snap.famine = st.famine;
  snap.next_id = st.next_id;
  snap.items = st.items;
  return snap;
}

static void restore_snapshot(State &st, const Snapshot &snap) {
  st.turn = snap.turn;
  st.gold = snap.gold;
  st.food = snap.food;
  st.faith = snap.faith;
  st.famine = snap.famine;
  st.next_id = snap.next_id;
  st.items = snap.items;
}

void push_history(State &st) {
  if (static_cast<int>(st.history.size()) >= HISTORY_LIMIT) {
    st.history.erase(st.history.begin());
  }
  st.history.push_back(take_snapshot(st));
}

void discard_last(State &st) {
  if (!st.history.empty()) {
    st.history.pop_back();
  }
}

string undo_last(State &st) {
  if (st.history.empty()) {
    return "ERR EMPTY_HISTORY";
  }
  Snapshot snap = st.history.back();
  st.history.pop_back();
  restore_snapshot(st, snap);
  return "OK UNDO";
}
