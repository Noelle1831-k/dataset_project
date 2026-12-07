#include "app.hpp"

static vector<string> dispatch(World &world, const vector<string> &toks) {
  const string &command = toks[0];
  if (command == "INIT") {
    return cmdInit(world, toks);
  }
  if (!world.initialized) {
    return vector<string>{"ERR NOINIT"};
  }
  if (command == "ADD") {
    return cmdAdd(world, toks);
  }
  if (command == "UPDATE") {
    return cmdUpdate(world, toks);
  }
  if (command == "DELETE") {
    return cmdDelete(world, toks);
  }
  if (command == "UNDO") {
    return cmdUndo(world, toks);
  }
  if (command == "LIST") {
    return cmdList(world, toks);
  }
  if (command == "TOP") {
    return cmdTop(world, toks);
  }
  if (command == "STATS") {
    if (toks.size() != 1) {
      return vector<string>{"ERR ARGS"};
    }
    return cmdStats(world);
  }
  return vector<string>{"ERR DOMAIN"};
}

int main() {
  ios::sync_with_stdio(false);
  World world;
  string line;
  while (getline(cin, line)) {
    vector<string> toks = tokenize(line);
    if (toks.empty()) {
      continue;
    }
    if (toks[0] == "QUIT") {
      break;
    }
    vector<string> out = dispatch(world, toks);
    for (size_t i = 0; i < out.size(); ++i) {
      cout << out[i] << "\n";
    }
  }
  return 0;
}
