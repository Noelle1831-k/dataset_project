#include "app.hpp"

#include <iostream>

using namespace std;

static const char *QUIT_SIGNAL = " QUIT";

string handle(Store &store, const string &line) {
  vector<string> tokens = split_line(line);
  if (tokens.empty()) {
    return "";
  }
  const string &cmd = tokens[0];
  if (cmd == "ADDPLACE") {
    if (tokens.size() != 4) {
      return "ERR SYNTAX";
    }
    int pid = 0;
    string name;
    if (!parse_id(tokens[1], &pid) || !parse_word(tokens[2], &name)) {
      return "ERR ARG";
    }
    string category = parse_category(tokens[3]);
    if (category.empty()) {
      return "ERR CATEGORY";
    }
    return add_place(store, pid, name, category);
  }
  if (cmd == "ADDROUTE") {
    if (tokens.size() != 5) {
      return "ERR SYNTAX";
    }
    int src = 0;
    int dst = 0;
    long long minutes = 0;
    if (!parse_id(tokens[1], &src) || !parse_id(tokens[2], &dst) ||
        !parse_int(tokens[3], 1, MAX_MINUTES, &minutes)) {
      return "ERR ARG";
    }
    string mode = parse_mode(tokens[4]);
    if (mode.empty()) {
      return "ERR MODE";
    }
    if (src == dst) {
      return "ERR SELF_ROUTE";
    }
    return add_route(store, src, dst, static_cast<int>(minutes), mode);
  }
  if (cmd == "DELPLACE") {
    if (tokens.size() != 2) {
      return "ERR SYNTAX";
    }
    int pid = 0;
    if (!parse_id(tokens[1], &pid)) {
      return "ERR ARG";
    }
    return del_place(store, pid);
  }
  if (cmd == "MARK") {
    if (tokens.size() != 3) {
      return "ERR SYNTAX";
    }
    int pid = 0;
    int flag = 0;
    if (!parse_id(tokens[1], &pid) || !parse_flag(tokens[2], &flag)) {
      return "ERR ARG";
    }
    return mark(store, pid, flag);
  }
  if (cmd == "CONTACT") {
    if (tokens.size() != 3) {
      return "ERR SYNTAX";
    }
    int pid = 0;
    int phone = 0;
    if (!parse_id(tokens[1], &pid) || !parse_phone(tokens[2], &phone)) {
      return "ERR ARG";
    }
    return contact(store, pid, phone);
  }
  if (cmd == "ROUTE") {
    if (tokens.size() != 3) {
      return "ERR SYNTAX";
    }
    int src = 0;
    int dst = 0;
    if (!parse_id(tokens[1], &src) || !parse_id(tokens[2], &dst)) {
      return "ERR ARG";
    }
    if (!store.has_place(src) || !store.has_place(dst)) {
      return "ERR NO_PLACE";
    }
    return format_route(store, src, dst);
  }
  if (cmd == "NEARBY") {
    if (tokens.size() != 3) {
      return "ERR SYNTAX";
    }
    int pid = 0;
    long long k = 0;
    if (!parse_id(tokens[1], &pid) || !parse_int(tokens[2], 1, 1000, &k)) {
      return "ERR ARG";
    }
    if (!store.has_place(pid)) {
      return "ERR NO_PLACE";
    }
    return format_nearby(store, pid, static_cast<int>(k));
  }
  if (cmd == "RANK") {
    if (tokens.size() != 2) {
      return "ERR SYNTAX";
    }
    long long k = 0;
    if (!parse_int(tokens[1], 1, 1000, &k)) {
      return "ERR ARG";
    }
    return format_rank(store, static_cast<int>(k));
  }
  if (cmd == "STATS") {
    if (tokens.size() != 1) {
      return "ERR SYNTAX";
    }
    return format_stats(store);
  }
  if (cmd == "UNDO") {
    if (tokens.size() != 1) {
      return "ERR SYNTAX";
    }
    return undo(store);
  }
  if (cmd == "QUIT") {
    return QUIT_SIGNAL;
  }
  return "ERR SYNTAX";
}

int main() {
  Store store;
  string line;
  while (getline(cin, line)) {
    string result = handle(store, line);
    if (result.empty()) {
      continue;
    }
    if (result == QUIT_SIGNAL) {
      break;
    }
    cout << result << "\n";
  }
  return 0;
}
