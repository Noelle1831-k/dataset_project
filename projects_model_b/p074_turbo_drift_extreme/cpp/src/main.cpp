#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
Response failure(Status status, const string& code) {
  Response response(status);
  response.lines.push_back("ERR " + code);
  return response;
}

Response dispatch(OperationEngine& engine, Registry& registry,
                  const string& command, const FieldMap& fields) {
  if (command == "EXIT" || command == "QUIT") {
    Response response(Status::Ok);
    response.stop = true;
    return response;
  }
  if (command == "REGISTER") return engine.registerDriver(fields);
  if (command == "TUNE") return engine.tune(fields);
  if (command == "RUN") return engine.run(fields);
  if (command == "UNDO") {
    if (!fields.values.empty()) return failure(Status::BadArg, "ARG");
    return engine.undo();
  }
  if (command == "FILTER") return SearchEngine::filter(registry, fields);
  if (command == "LEADERBOARD") return SearchEngine::leaderboard(registry, fields);
  if (command == "STATS") {
    if (!fields.values.empty()) return failure(Status::BadArg, "ARG");
    Response response(Status::Ok);
    response.lines.push_back(
        MetricsCalculator::formatStats(MetricsCalculator::evaluate(registry.allDrivers())));
    return response;
  }
  return failure(Status::BadArg, "CMD");
}

Response processLine(OperationEngine& engine, Registry& registry, const string& line) {
  vector<string> tokens = lexer::tokenize(line);
  if (tokens.empty()) return Response(Status::Ok);
  string command = lexer::upper(tokens[0]);
  FieldMap fields = lexer::parseFields(tokens, 1);
  return dispatch(engine, registry, command, fields);
}
}  // namespace

int main() {
  Registry registry;
  Journal journal;
  OperationEngine engine(registry, journal);
  string line;
  while (getline(cin, line)) {
    try {
      Response response = processLine(engine, registry, line);
      for (const string& output : response.lines) cout << output << "\n";
      if (response.stop) break;
    } catch (const LexError&) {
      cout << "ERR ARG\n";
    } catch (const std::exception&) {
      cout << "ERR ARG\n";
    }
  }
  return 0;
}
