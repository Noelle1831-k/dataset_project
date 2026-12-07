#include "app.hpp"
#include <iostream>

using namespace std;

static vector<string> doInit(World &w, History &h, const vector<string> &tokens) {
  vector<string> out;
  if (tokens.size() != 3) {
    out.push_back("ERR ARGS");
    return out;
  }
  long long width = 0;
  long long height = 0;
  if (!parseIntArg(tokens, 1, 1, 99, width) || !parseIntArg(tokens, 2, 1, 99, height)) {
    out.push_back("ERR RANGE");
    return out;
  }
  worldReset(w, static_cast<int>(width), static_cast<int>(height));
  historyClear(h);
  char buf[64];
  snprintf(buf, sizeof(buf), "OK INIT %lld %lld", width, height);
  out.push_back(string(buf));
  return out;
}

static vector<string> mutate(World &w, History &h, int op, const vector<string> &tokens) {
  vector<string> out;
  historyPush(h, w);
  string line;
  if (op == 0) {
    line = addEntity(w, tokens);
  } else if (op == 1) {
    line = moveEntity(w, tokens);
  } else if (op == 2) {
    line = shoot(w, tokens);
  } else {
    line = step(w, tokens);
  }
  if (line.size() >= 3 && line.compare(0, 3, "ERR") == 0) {
    h.stack.pop_back();
    out.push_back(line);
    return out;
  }
  out.push_back(line);
  return out;
}

static vector<string> doUndo(World &w, History &h, const vector<string> &tokens) {
  vector<string> out;
  if (tokens.size() != 2) {
    out.push_back("ERR ARGS");
    return out;
  }
  long long n = 0;
  if (!parseIntArg(tokens, 1, 1, 50, n)) {
    out.push_back("ERR RANGE");
    return out;
  }
  out.push_back(undoCommand(w, h, n));
  return out;
}

vector<string> dispatch(World &w, History &h, const vector<string> &tokens) {
  vector<string> out;
  const string &cmd = tokens[0];
  if (cmd == "INIT") {
    return doInit(w, h, tokens);
  }
  if (!w.inited) {
    out.push_back("ERR NOINIT");
    return out;
  }
  if (cmd == "ADD") {
    return mutate(w, h, 0, tokens);
  }
  if (cmd == "MOVE") {
    return mutate(w, h, 1, tokens);
  }
  if (cmd == "SHOOT") {
    return mutate(w, h, 2, tokens);
  }
  if (cmd == "STEP") {
    return mutate(w, h, 3, tokens);
  }
  if (cmd == "UNDO") {
    return doUndo(w, h, tokens);
  }
  if (cmd == "QUERY") {
    return dispatchQuery(w, tokens);
  }
  if (cmd == "RANK") {
    return rankCommand(w, tokens);
  }
  if (cmd == "STATS") {
    if (tokens.size() != 1) {
      out.push_back("ERR ARGS");
      return out;
    }
    return statsReport(w, h);
  }
  if (cmd == "STATE") {
    if (tokens.size() != 1) {
      out.push_back("ERR ARGS");
      return out;
    }
    return stateReport(w, h);
  }
  out.push_back("ERR SYNTAX");
  return out;
}

int main(void) {
  World world;
  world.inited = 0;
  world.width = 10;
  world.height = 10;
  world.tick = 0;
  world.score = 0;
  world.kills = 0;
  world.losses = 0;
  world.nextPid = 1;
  History hist;
  string raw;
  while (getline(cin, raw)) {
    vector<string> tokens = tokenize(raw);
    if (tokens.empty()) {
      continue;
    }
    if (tokens[0] == "QUIT") {
      break;
    }
    vector<string> out = dispatch(world, hist, tokens);
    for (size_t i = 0; i < out.size(); i += 1) {
      cout << out[i] << "\n";
    }
  }
  return 0;
}
