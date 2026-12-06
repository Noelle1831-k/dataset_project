#include "app.hpp"

#include <iostream>

vector<string> cmdSim(Store &store, const vector<string> &args) {
  if (args.size() != 2) {
    return {"ERR SYNTAX"};
  }
  const string &bid = args[0];
  if (!validId(bid)) {
    return {"ERR BAD_ID"};
  }
  Body *body = store.get(bid);
  if (body == nullptr) {
    return {"ERR NOT_FOUND"};
  }
  ll days = 0;
  if (!parseIntStrict(args[1], days) || days < 0) {
    return {"ERR BAD_VALUE"};
  }
  ll rem = days % body->orbit;
  ll orbits = (days - rem) / body->orbit;
  ll phase = (rem * 360) / body->orbit;
  return {"OK SIM " + bid + " orbits=" + to_string(orbits) +
          " rem=" + to_string(rem) + " phase=" + to_string(phase)};
}

vector<string> cmdPath(Store &store, const vector<string> &args) {
  if (args.size() != 1) {
    return {"ERR SYNTAX"};
  }
  const string &bid = args[0];
  if (!validId(bid)) {
    return {"ERR BAD_ID"};
  }
  if (!store.has(bid)) {
    return {"ERR NOT_FOUND"};
  }
  vector<string> chain = store.chain(bid);
  if (chain.empty()) {
    return {"ERR CYCLE"};
  }
  string joined = chain[0];
  for (size_t i = 1; i < chain.size(); i += 1) {
    joined += ">" + chain[i];
  }
  return {"OK PATH " + bid + " depth=" + to_string(chain.size() - 1) + " chain=" + joined};
}

vector<string> dispatch(Store &store, const vector<string> &tokens) {
  const string &cmd = tokens[0];
  vector<string> args(tokens.begin() + 1, tokens.end());
  if (cmd == "ADD") {
    return cmdAdd(store, args);
  }
  if (cmd == "UPDATE") {
    return cmdUpdate(store, args);
  }
  if (cmd == "DEL") {
    return cmdDel(store, args);
  }
  if (cmd == "UNDO") {
    if (!args.empty()) {
      return {"ERR SYNTAX"};
    }
    return handleUndo(store);
  }
  if (cmd == "LIST") {
    return cmdList(store, args);
  }
  if (cmd == "TOPK") {
    return cmdTopk(store, args);
  }
  if (cmd == "SIM") {
    return cmdSim(store, args);
  }
  if (cmd == "PATH") {
    return cmdPath(store, args);
  }
  if (cmd == "WINDOW") {
    return cmdWindow(store, args);
  }
  if (cmd == "STATS") {
    if (!args.empty()) {
      return {"ERR SYNTAX"};
    }
    return cmdStats(store);
  }
  return {"ERR UNKNOWN_CMD"};
}

int main() {
  Store store;
  string line;
  while (getline(cin, line)) {
    vector<string> tokens = tokenize(line);
    if (tokens.empty()) {
      continue;
    }
    if (tokens[0] == "QUIT") {
      break;
    }
    vector<string> reply = dispatch(store, tokens);
    for (size_t i = 0; i < reply.size(); i += 1) {
      cout << reply[i] << "\n";
    }
  }
  return 0;
}
