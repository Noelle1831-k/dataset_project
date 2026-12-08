#include "common.hpp"
using namespace std;
using namespace engine;

int main() {
  OperationEngine engine;
  string raw;
  while (getline(cin, raw)) {
    ParsedLine parsed;
    bool blank = false;
    Status status = lexParseLine(raw, parsed, blank);
    if (blank) continue;
    if (status != Status::Ok) {
      cout << "ERR " << lexStatusName(status) << "\n";
      continue;
    }
    if (parsed.command == "EXIT" || parsed.command == "QUIT") {
      if (!parsed.args.empty()) {
        cout << "ERR BAD_ARG\n";
        continue;
      }
      break;
    }
    vector<string> lines;
    status = engine.execute(parsed, lines);
    if (status != Status::Ok) {
      cout << "ERR " << lexStatusName(status) << "\n";
      continue;
    }
    for (const string &line : lines) cout << line << "\n";
  }
  return 0;
}
