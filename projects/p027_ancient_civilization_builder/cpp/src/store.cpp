#include "app.hpp"

const int COST_GOLD[3] = {20, 35, 30};
const int COST_FAITH[3] = {0, 10, 0};

void reset_state(State &st, long long gold, long long food, long long faith) {
  st.init = true;
  st.turn = 0;
  st.gold = gold;
  st.food = food;
  st.faith = faith;
  st.famine = 0;
  st.next_id = 1;
  st.items.clear();
  st.history.clear();
}

Item *find_item(State &st, int id) {
  for (size_t i = 0; i < st.items.size(); i += 1) {
    if (st.items[i].id == id) {
      return &st.items[i];
    }
  }
  return NULL;
}

Item *add_item(State &st, int kind, int workers) {
  Item item;
  item.id = st.next_id;
  item.kind = kind;
  item.level = 1;
  item.workers = workers;
  item.active = true;
  st.next_id = st.next_id + 1;
  st.items.push_back(item);
  return &st.items.back();
}

long long total_workers(const State &st) {
  long long total = 0;
  for (size_t i = 0; i < st.items.size(); i += 1) {
    if (st.items[i].active) {
      total += st.items[i].workers;
    }
  }
  return total;
}

void clamp_resource(long long &value) {
  if (value > MAX_RESOURCE) {
    value = MAX_RESOURCE;
  }
  if (value < 0) {
    value = 0;
  }
}
