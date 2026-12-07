#include "app.hpp"

// Command router and stdin -> stdout execution loop.

#include <cctype>
#include <iostream>

static string handle_init(Store &store, const vector<string> &toks) {
  if (toks.size() != 3) {
    return "ERR ARGS";
  }
  long long cash = 0;
  long long cap = 0;
  bool cash_ok = parse_non_negative_token(toks[1], cash);
  bool cap_ok = parse_bounds_token(toks[2], 1, 200, cap);
  if (!cash_ok || !cap_ok) {
    return "ERR RANGE";
  }
  store_reset(store, cash, static_cast<int>(cap));
  return "OK " + std::to_string(cash) + " " + std::to_string(cap);
}

static string handle_add(Store &store, const vector<string> &toks) {
  if (toks.size() != 6) {
    return "ERR ARGS";
  }
  long long cid = 0;
  long long risk = 0;
  long long capital = 0;
  long long goal = 0;
  bool ok = parse_int_token(toks[1], cid);
  ok = parse_bounds_token(toks[3], 1, 5, risk) && ok;
  ok = parse_non_negative_token(toks[4], capital) && ok;
  ok = parse_non_negative_token(toks[5], goal) && ok;
  if (!ok || cid <= 0) {
    return "ERR RANGE";
  }
  if (!name_is_valid(toks[2])) {
    return "ERR ARGS";
  }
  string err = add_client(store, static_cast<int>(cid), toks[2],
                          static_cast<int>(risk), capital, goal);
  if (!err.empty()) {
    return "ERR " + err;
  }
  return "OK " + std::to_string(cid);
}

static string handle_advise(Store &store, const vector<string> &toks) {
  if (toks.size() != 6) {
    return "ERR ARGS";
  }
  long long cid = 0;
  if (!parse_int_token(toks[1], cid) || cid <= 0) {
    return "ERR RANGE";
  }
  int alloc[4] = {0, 0, 0, 0};
  int i = 2;
  while (i < 6) {
    long long part = 0;
    if (!parse_non_negative_token(toks[i], part) || part > 10000) {
      return "ERR RANGE";
    }
    alloc[i - 2] = static_cast<int>(part);
    i++;
  }
  if (alloc[0] + alloc[1] + alloc[2] + alloc[3] != 10000) {
    return "ERR SUM";
  }
  string err = advise_client(store, static_cast<int>(cid), alloc);
  if (!err.empty()) {
    return "ERR " + err;
  }
  Client *client = store_client(store, static_cast<int>(cid));
  return "OK " + std::to_string(cid) + " " + std::to_string(client->score);
}

static string handle_step(Store &store, const vector<string> &toks) {
  if (toks.size() != 2) {
    return "ERR ARGS";
  }
  long long n = 0;
  if (!parse_bounds_token(toks[1], 1, 1000, n)) {
    return "ERR RANGE";
  }
  if (store.capacity == 0) {
    return "ERR STATE";
  }
  advance_ticks(store, static_cast<int>(n));
  return "OK " + std::to_string(store.tick) + " " + std::to_string(store.wealth);
}

static string handle_del(Store &store, const vector<string> &toks) {
  if (toks.size() != 2) {
    return "ERR ARGS";
  }
  long long cid = 0;
  if (!parse_int_token(toks[1], cid) || cid <= 0) {
    return "ERR RANGE";
  }
  string err = delete_client(store, static_cast<int>(cid));
  if (!err.empty()) {
    return "ERR " + err;
  }
  return "OK " + std::to_string(cid);
}

static string handle_query(Store &store, const vector<string> &toks) {
  if (toks.size() != 2) {
    return "ERR ARGS";
  }
  long long cid = 0;
  if (!parse_int_token(toks[1], cid) || cid <= 0) {
    return "ERR RANGE";
  }
  Client *client = store_client(store, static_cast<int>(cid));
  if (client == NULL) {
    return "ERR NOTFOUND";
  }
  return client_line(*client) + "\n" + alloc_line(*client);
}

static string handle_list(Store &store, const vector<string> &toks) {
  int risk = -1;
  if (toks.size() > 1) {
    if (toks.size() != 2) {
      return "ERR ARGS";
    }
    long long value = 0;
    if (!parse_bounds_token(toks[1], 1, 5, value)) {
      return "ERR RANGE";
    }
    risk = static_cast<int>(value);
  }
  vector<int> picked;
  select_clients(store, risk, picked);
  if (picked.empty()) {
    return "EMPTY";
  }
  string out;
  for (size_t i = 0; i < picked.size(); i++) {
    if (i > 0) {
      out += "\n";
    }
    out += client_line(store.clients[picked[i]]);
  }
  return out;
}

static string handle_rank(Store &store, const vector<string> &toks) {
  if (toks.size() != 2) {
    return "ERR ARGS";
  }
  long long k = 0;
  if (!parse_bounds_token(toks[1], 1, 200, k)) {
    return "ERR RANGE";
  }
  vector<int> picked;
  top_k(store, static_cast<int>(k), picked);
  if (picked.empty()) {
    return "EMPTY";
  }
  string out;
  for (size_t i = 0; i < picked.size(); i++) {
    if (i > 0) {
      out += "\n";
    }
    out += std::to_string(i + 1) + " " + client_line(store.clients[picked[i]]);
  }
  return out;
}

static string handle_stats(Store &store, const vector<string> &toks) {
  if (toks.size() != 1) {
    return "ERR ARGS";
  }
  string detail = "DETAIL " + std::to_string(median_score(store));
  detail += " " + std::to_string(outlier_count(store));
  return stats_line(store) + "\n" + detail;
}

static string dispatch(Store &store, const string &line) {
  vector<string> toks = tokenize_line(line);
  if (toks.empty()) {
    return "";
  }
  string cmd = toks[0];
  for (size_t i = 0; i < cmd.size(); i++) {
    cmd[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(cmd[i])));
  }
  if (cmd == "INIT") {
    return handle_init(store, toks);
  }
  if (cmd == "ADDCLIENT") {
    return handle_add(store, toks);
  }
  if (cmd == "ADVISE") {
    return handle_advise(store, toks);
  }
  if (cmd == "STEP") {
    return handle_step(store, toks);
  }
  if (cmd == "DELCLIENT") {
    return handle_del(store, toks);
  }
  if (cmd == "QUERY") {
    return handle_query(store, toks);
  }
  if (cmd == "LIST") {
    return handle_list(store, toks);
  }
  if (cmd == "RANK") {
    return handle_rank(store, toks);
  }
  if (cmd == "STATS") {
    return handle_stats(store, toks);
  }
  if (cmd == "STATE") {
    if (toks.size() != 1) {
      return "ERR ARGS";
    }
    return state_line(store);
  }
  if (cmd == "UNDO") {
    if (toks.size() != 1) {
      return "ERR ARGS";
    }
    string kind = record_undo(store);
    if (kind.empty()) {
      return "ERR EMPTY";
    }
    return "OK UNDO " + kind;
  }
  return "ERR SYNTAX";
}

static string trim_line(const string &raw) {
  size_t start = 0;
  size_t end = raw.size();
  while (start < end && std::isspace(static_cast<unsigned char>(raw[start]))) {
    start++;
  }
  while (end > start && std::isspace(static_cast<unsigned char>(raw[end - 1]))) {
    end--;
  }
  return raw.substr(start, end - start);
}

static bool is_quit(const string &line) {
  string up = line;
  for (size_t i = 0; i < up.size(); i++) {
    up[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(up[i])));
  }
  return up == "QUIT";
}

int main(void) {
  Store store;
  string raw;
  while (std::getline(std::cin, raw)) {
    string line = trim_line(raw);
    if (line.empty()) {
      continue;
    }
    if (is_quit(line)) {
      break;
    }
    string out = dispatch(store, line);
    if (!out.empty()) {
      std::cout << out << "\n";
    }
  }
  return 0;
}
