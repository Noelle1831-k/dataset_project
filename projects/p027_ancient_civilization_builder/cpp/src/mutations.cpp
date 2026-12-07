#include "app.hpp"

using namespace std;

static string check_resources(const State &st, int kind) {
  if (st.gold < COST_GOLD[kind]) {
    return "ERR NO_GOLD";
  }
  if (st.faith < COST_FAITH[kind]) {
    return "ERR NO_FAITH";
  }
  return "";
}

string apply_build(State &st, int kind, int workers) {
  string err = check_resources(st, kind);
  if (!err.empty()) {
    return err;
  }
  st.gold -= COST_GOLD[kind];
  st.faith -= COST_FAITH[kind];
  Item *item = add_item(st, kind, workers);
  return "OK " + to_string(item->id);
}

string apply_upgrade(State &st, int id) {
  Item *item = find_item(st, id);
  if (item == NULL) {
    return "ERR NOT_FOUND";
  }
  if (!item->active) {
    return "ERR INACTIVE";
  }
  if (item->level >= 5) {
    return "ERR MAX_LEVEL";
  }
  long long cost = 15LL * item->level;
  if (st.gold < cost) {
    return "ERR NO_GOLD";
  }
  st.gold -= cost;
  item->level += 1;
  return "OK " + to_string(item->id) + " " + to_string(item->level);
}

string apply_raze(State &st, int id) {
  Item *item = find_item(st, id);
  if (item == NULL) {
    return "ERR NOT_FOUND";
  }
  if (!item->active) {
    return "ERR INACTIVE";
  }
  item->active = false;
  return "OK " + to_string(item->id);
}

void tick_income(State &st) {
  for (size_t i = 0; i < st.items.size(); i += 1) {
    Item &item = st.items[i];
    if (!item.active) {
      continue;
    }
    if (item.kind == KIND_HOUSE) {
      st.gold += item.workers;
      st.food += static_cast<long long>(item.workers) * 2;
    } else if (item.kind == KIND_TEMPLE) {
      st.gold += 1;
      st.faith += item.workers;
    } else if (item.kind == KIND_MARKET) {
      st.gold += static_cast<long long>(item.workers) * 3;
    }
  }
}

string apply_step(State &st, int ticks) {
  for (int t = 0; t < ticks; t += 1) {
    st.turn += 1;
    tick_income(st);
    long long consumed = total_workers(st) / 2;
    st.food -= consumed;
    if (st.food < 0) {
      st.food = 0;
      st.famine += 1;
    }
    if (st.turn % 5 == 0) {
      st.faith = st.faith * 2;
    }
    clamp_resource(st.gold);
    clamp_resource(st.food);
    clamp_resource(st.faith);
  }
  return "OK " + to_string(st.turn) + " " + to_string(st.gold) + " " + to_string(st.food) + " " + to_string(st.faith);
}

string dispatch_mutation(State &st, const string &verb, const vector<string> &tokens) {
  if (verb == "BUILD") {
    int kind = kind_from_token(tokens[1]);
    if (kind < 0) {
      return "ERR BAD_KIND";
    }
    long long workers = 0;
    if (!parse_uint(tokens[2], 0, 99, workers)) {
      return "ERR BAD_NUM";
    }
    push_history(st);
    string out = apply_build(st, kind, static_cast<int>(workers));
    if (out.compare(0, 4, "ERR ") == 0) {
      discard_last(st);
    }
    return out;
  }
  if (verb == "UPGRADE") {
    long long id = 0;
    if (!parse_uint(tokens[1], 0, 100000000LL, id)) {
      return "ERR BAD_NUM";
    }
    push_history(st);
    string out = apply_upgrade(st, static_cast<int>(id));
    if (out.compare(0, 4, "ERR ") == 0) {
      discard_last(st);
    }
    return out;
  }
  if (verb == "RAZE") {
    long long id = 0;
    if (!parse_uint(tokens[1], 0, 100000000LL, id)) {
      return "ERR BAD_NUM";
    }
    push_history(st);
    string out = apply_raze(st, static_cast<int>(id));
    if (out.compare(0, 4, "ERR ") == 0) {
      discard_last(st);
    }
    return out;
  }
  if (verb == "STEP") {
    long long ticks = 0;
    if (!parse_uint(tokens[1], 1, 100, ticks)) {
      return "ERR BAD_NUM";
    }
    push_history(st);
    return apply_step(st, static_cast<int>(ticks));
  }
  return "ERR UNKNOWN";
}
