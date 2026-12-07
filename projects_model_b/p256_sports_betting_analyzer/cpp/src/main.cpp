#include "common.hpp"
using namespace std;
using namespace engine;

static vector<string> dispatch(OperationEngine &engine, const string &command, const Tokens &tokens) {
  if (command == "REGISTER") return engine.register_match(tokens);
  if (command == "UPDATE") return engine.update(tokens);
  if (command == "REMOVE") return engine.remove(tokens);
  if (command == "EVAL") return engine.evaluate(tokens);
  if (command == "QUERY") return engine.query(tokens);
  if (command == "ROLLBACK") return engine.rollback(tokens);
  throw ProtocolError("SYNTAX");
}

int main() {
  ios::sync_with_stdio(false);
  OperationEngine engine;
  string line;
  while (getline(cin, line)) {
    if (line.find_first_not_of(" \t\r\n\v\f") == string::npos) continue;
    try {
      const Parsed parsed = tokenize_line(line);
      if (!parsed.present) continue;
      if (parsed.command == "EXIT" || parsed.command == "QUIT") {
        if (!parsed.tokens.empty()) throw ProtocolError("BAD_ARG");
        cout << "OK EXIT\n";
        break;
      }
      const vector<string> output = dispatch(engine, parsed.command, parsed.tokens);
      for (const string &row : output) cout << row << '\n';
    } catch (const ProtocolError &error) {
      cout << "ERR " << error.code << '\n';
    } catch (...) {
      cout << "ERR BAD_ARG\n";
    }
  }
  return 0;
}
