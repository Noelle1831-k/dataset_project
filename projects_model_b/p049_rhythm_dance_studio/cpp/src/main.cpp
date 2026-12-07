#include "common.hpp"

using namespace std;
using namespace engine;

int main() {
  ios::sync_with_stdio(false);
  Engine state;
  string line;
  while (getline(cin, line)) {
    vector<string> tokens = splitLine(line);
    if (tokens.empty()) {
      continue;
    }
    Decoded decoded = decode(tokens);
    if (!decoded.ok) {
      cout << "ERR " << decoded.code << "\n";
      continue;
    }
    if (decoded.cmd == "EXIT" || decoded.cmd == "QUIT") {
      break;
    }
    vector<string> lines = ops::dispatch(state, decoded.cmd, decoded.args);
    for (const string& row : lines) {
      cout << row << "\n";
    }
  }
  cout.flush();
  return 0;
}
