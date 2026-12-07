#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::dispatch(OperationEngine &engine, const string &command,
                                const Args &args, bool &stop) {
  stop = false;
  if (command == "EXIT" || command == "QUIT") {
    if (!args.empty()) {
      throw CliError(Status::Syntax);
    }
    stop = true;
    return {};
  }
  if (command == "ADD") {
    return engine.add(args);
  }
  if (command == "LINK") {
    return engine.link(args);
  }
  if (command == "UPDATE") {
    return engine.update(args);
  }
  if (command == "REMOVE") {
    return engine.remove(args);
  }
  if (command == "ROLLBACK") {
    return engine.rollback(args);
  }
  if (command == "FILTER") {
    return filter_nodes(engine.registry, args);
  }
  if (command == "REPORT") {
    return render_report(engine.registry, args);
  }
  throw CliError(Status::UnknownCmd);
}

vector<string> engine::run(istream &input) {
  OperationEngine engine;
  vector<string> output;
  string raw;
  while (getline(input, raw)) {
    try {
      optional<Lexed> parsed = parse_line(raw);
      if (!parsed.has_value()) {
        continue;
      }
      bool stop = false;
      vector<string> lines = dispatch(engine, parsed->command, parsed->args, stop);
      output.insert(output.end(), lines.begin(), lines.end());
      if (stop) {
        break;
      }
    } catch (const CliError &error) {
      output.push_back("ERR " + string(status_text(error.status())));
    } catch (const exception &) {
      output.push_back("ERR INTERNAL");
    }
  }
  return output;
}

int main() {
  ios::sync_with_stdio(false);
  vector<string> output = engine::run(cin);
  for (const string &line : output) {
    cout << line << '\n';
  }
  return 0;
}
