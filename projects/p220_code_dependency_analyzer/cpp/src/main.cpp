#include "app.hpp"

#include <iostream>

using namespace std;

static void emit(const string &text) {
  printf("%s\n", text.c_str());
}

static bool read_id(const string &text, int &out, string &error) {
  long long value = 0;
  if (!parse_integer(text, value)) {
    error = "ERR PARSE";
    return false;
  }
  if (value < 1 || value > MAX_ID) {
    error = "ERR ARGS";
    return false;
  }
  out = static_cast<int>(value);
  return true;
}

static string reject_status(MutationStatus status, int nid) {
  if (status == M_DUP) {
    return "ERR DUP " + to_string(nid);
  }
  if (status == M_NOTFOUND) {
    return "ERR NOTFOUND " + to_string(nid);
  }
  if (status == M_FULL) {
    return "ERR FULL";
  }
  return "ERR ARGS";
}

static void handle_add(Store &store, History &history, const vector<string> &tokens) {
  if (tokens.size() != 5) {
    emit("ERR PARSE");
    return;
  }
  int nid = 0;
  string error;
  if (!read_id(tokens[1], nid, error)) {
    emit(error);
    return;
  }
  if (!is_name(tokens[2])) {
    emit("ERR ARGS");
    return;
  }
  string kind;
  if (!parse_kind(tokens[3], kind)) {
    emit("ERR KIND " + tokens[3]);
    return;
  }
  long long raw_loc = 0;
  if (!parse_integer(tokens[4], raw_loc)) {
    emit("ERR PARSE");
    return;
  }
  if (raw_loc < 0 || raw_loc > MAX_LOC) {
    emit("ERR ARGS");
    return;
  }
  MutationStatus status = insert_node(store, history, nid, tokens[2], kind,
                                      static_cast<int>(raw_loc));
  if (status == M_OK) {
    emit("OK ADDED " + to_string(nid));
  } else {
    emit(reject_status(status, nid));
  }
}

static void handle_dep(Store &store, History &history, const vector<string> &tokens, bool linked) {
  if (tokens.size() != 3) {
    emit("ERR PARSE");
    return;
  }
  int src = 0;
  int dst = 0;
  string error;
  if (!read_id(tokens[1], src, error)) {
    emit(error);
    return;
  }
  if (!read_id(tokens[2], dst, error)) {
    emit(error);
    return;
  }
  if (src == dst) {
    emit("ERR SELF " + to_string(src));
    return;
  }
  if (!store.has_node(src)) {
    emit("ERR NOTFOUND " + to_string(src));
    return;
  }
  if (!store.has_node(dst)) {
    emit("ERR NOTFOUND " + to_string(dst));
    return;
  }
  MutationStatus status;
  if (linked) {
    status = link_nodes(store, history, src, dst);
  } else {
    status = unlink_nodes(store, history, src, dst);
  }
  if (status == M_OK) {
    if (linked) {
      emit("OK DEP " + to_string(src) + " " + to_string(dst));
    } else {
      emit("OK UNDEP " + to_string(src) + " " + to_string(dst));
    }
  } else if (status == M_NOEDGE) {
    emit("ERR NOEDGE " + to_string(src) + " " + to_string(dst));
  } else {
    emit(reject_status(status, src));
  }
}

static void handle_del(Store &store, History &history, const vector<string> &tokens) {
  if (tokens.size() != 2) {
    emit("ERR PARSE");
    return;
  }
  int nid = 0;
  string error;
  if (!read_id(tokens[1], nid, error)) {
    emit(error);
    return;
  }
  int removed = 0;
  MutationStatus status = delete_node(store, history, nid, removed);
  if (status == M_OK) {
    emit("OK DEL " + to_string(nid) + " " + to_string(removed));
  } else {
    emit("ERR NOTFOUND " + to_string(nid));
  }
}

static void handle_impact(Store &store, const vector<string> &tokens) {
  if (tokens.size() != 2) {
    emit("ERR PARSE");
    return;
  }
  int nid = 0;
  string error;
  if (!read_id(tokens[1], nid, error)) {
    emit(error);
    return;
  }
  if (!store.has_node(nid)) {
    emit("ERR NOTFOUND " + to_string(nid));
    return;
  }
  emit(impact_line(nid, reverse_reach(store, nid)));
}

static void handle_cycle(Store &store, const vector<string> &tokens) {
  if (tokens.size() != 1) {
    emit("ERR PARSE");
    return;
  }
  vector<int> cycle;
  bool found = find_cycle(store, cycle);
  emit(cycle_line(found, cycle));
}

static void handle_rank(Store &store, const vector<string> &tokens) {
  if (tokens.size() != 2 && tokens.size() != 3) {
    emit("ERR PARSE");
    return;
  }
  long long count = 0;
  if (!parse_integer(tokens[1], count)) {
    emit("ERR PARSE");
    return;
  }
  if (count < 1 || count > MAX_ID) {
    emit("ERR ARGS");
    return;
  }
  string kind = "";
  string *kind_ptr = NULL;
  if (tokens.size() == 3) {
    if (!parse_kind(tokens[2], kind)) {
      emit("ERR KIND " + tokens[2]);
      return;
    }
    kind_ptr = &kind;
  }
  vector<RankEntry> pairs;
  rank_nodes(store, static_cast<int>(count), kind_ptr, pairs);
  emit(rank_line(static_cast<int>(count), pairs));
}

static void handle_stats(Store &store, const vector<string> &tokens) {
  if (tokens.size() != 1) {
    emit("ERR PARSE");
    return;
  }
  emit(stats_line(store));
}

static void handle_undo(Store &store, History &history, const vector<string> &tokens) {
  if (tokens.size() != 2) {
    emit("ERR PARSE");
    return;
  }
  long long count = 0;
  if (!parse_integer(tokens[1], count)) {
    emit("ERR PARSE");
    return;
  }
  if (count < 1 || count > MAX_HISTORY) {
    emit("ERR ARGS");
    return;
  }
  int applied = history_undo(store, history, static_cast<int>(count));
  emit("OK UNDO " + to_string(applied));
}

static void dispatch(Store &store, History &history, const vector<string> &tokens) {
  const string &command = tokens[0];
  if (command == "ADD") {
    handle_add(store, history, tokens);
  } else if (command == "DEP") {
    handle_dep(store, history, tokens, true);
  } else if (command == "UNDEP") {
    handle_dep(store, history, tokens, false);
  } else if (command == "DEL") {
    handle_del(store, history, tokens);
  } else if (command == "IMPACT") {
    handle_impact(store, tokens);
  } else if (command == "CYCLE") {
    handle_cycle(store, tokens);
  } else if (command == "RANK") {
    handle_rank(store, tokens);
  } else if (command == "STATS") {
    handle_stats(store, tokens);
  } else if (command == "UNDO") {
    handle_undo(store, history, tokens);
  } else {
    emit("ERR UNKNOWN " + command);
  }
}

int main(void) {
  Store store;
  History history;
  history_init(history);
  string line;
  while (getline(cin, line)) {
    vector<string> tokens = tokenize(line);
    if (tokens.empty()) {
      continue;
    }
    if (tokens[0] == "QUIT") {
      if (tokens.size() != 1) {
        emit("ERR PARSE");
        continue;
      }
      emit("OK BYE");
      return 0;
    }
    dispatch(store, history, tokens);
  }
  return 0;
}
