#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::dispatch(const vector<string>& tokens,
                                Registry& registry,
                                OperationEngine& operation,
                                Journal& journal) {
  string command = commandOf(tokens);
  vector<string> args(tokens.begin() + 1, tokens.end());
  if (command == "REGISTER") {
    requireArity(args, 6);
    return {operation.addProvince(args)};
  }
  if (command == "MUSTER") {
    requireArity(args, 2);
    return {operation.muster(args)};
  }
  if (command == "MARCH") {
    requireArity(args, 3);
    return {operation.march(args)};
  }
  if (command == "FILTER") {
    return renderFilter(registry, args);
  }
  if (command == "REPORT") {
    if (args.size() > 1) {
      throw LexError("SYNTAX");
    }
    i64 limit = args.empty() ? 3 : boundedInt(args[0], 1, 10);
    return MetricsCalculator(registry).render(topProvinces(registry, limit));
  }
  if (command == "ROLLBACK") {
    requireArity(args, 1);
    i64 steps = boundedInt(args[0], 0, 10000);
    i64 depth = journal.rollback(registry, steps);
    return {"OK ROLLBACK " + to_string(steps) + " " + to_string(depth)};
  }
  throw LexError("SYNTAX");
}

int engine::run() {
  Registry registry;
  Journal journal;
  OperationEngine operation(registry, journal);
  string raw;
  while (getline(cin, raw)) {
    bool blank = true;
    for (char ch : raw) {
      if (!isspace(static_cast<unsigned char>(ch))) {
        blank = false;
        break;
      }
    }
    if (blank) {
      continue;
    }
    vector<string> lines;
    try {
      vector<string> tokens = tokenize(raw);
      string command = commandOf(tokens);
      if (command == "EXIT" || command == "QUIT") {
        break;
      }
      lines = dispatch(tokens, registry, operation, journal);
    } catch (const LexError& error) {
      lines.push_back("ERR " + error.code);
    } catch (const DomainError& error) {
      lines.push_back("ERR " + error.code);
    } catch (...) {
      lines.push_back("ERR INTERNAL");
    }
    for (const string& line : lines) {
      cout << line << '\n';
    }
  }
  return 0;
}

int main() {
  return engine::run();
}
