#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

struct Outcome {
  vector<string> lines;
  bool stop = false;
};

const vector<string> kStationKeys{"entity", "id", "zone", "hub"};
const vector<string> kRouteKeys{"entity", "id", "from", "to", "mode", "minutes",
                                "distance", "fare", "emission", "traffic"};
const vector<string> kUpdateKeys{"id", "minutes", "traffic", "status", "fare",
                                 "distance", "emission"};
const vector<string> kPlanKeys{"from", "to", "preference"};
const vector<string> kFilterKeys{"id", "mode", "from", "to", "status", "min_minutes",
                                 "max_minutes", "min_fare", "max_fare", "sort",
                                 "order", "limit"};
const vector<string> kReportKeys{"id", "mode", "from", "to", "status", "min_minutes",
                                 "max_minutes", "min_fare", "max_fare", "sort",
                                 "order", "limit", "scope"};

Outcome dispatch(const LexResult& parsed, OperationEngine& engine) {
  const string& command = parsed.command;
  const Params& params = parsed.params;
  if (command == "EXIT" || command == "QUIT") {
    ensureKeys(params, {});
    return Outcome{{}, true};
  }
  if (command == "REGISTER") {
    string entity = params.get("entity");
    if (entity == "station") ensureKeys(params, kStationKeys);
    else if (entity == "route") ensureKeys(params, kRouteKeys);
    else throw CliError(Status::BadArg);
    return Outcome{engine.registerEntity(params), false};
  }
  if (command == "UPDATE") {
    ensureKeys(params, kUpdateKeys);
    return Outcome{engine.update(params), false};
  }
  if (command == "REMOVE") {
    ensureKeys(params, {"id"});
    return Outcome{engine.remove(params), false};
  }
  if (command == "PLAN") {
    ensureKeys(params, kPlanKeys);
    return Outcome{engine.plan(params), false};
  }
  if (command == "ROLLBACK") {
    ensureKeys(params, {"steps"});
    return Outcome{engine.rollback(params), false};
  }
  if (command == "FILTER" || command == "REPORT") {
    ensureKeys(params, command == "FILTER" ? kFilterKeys : kReportKeys);
    if (command == "REPORT" && params.get("scope", "network") != "network") {
      throw CliError(Status::BadArg);
    }
    RouteQuery query(params);
    vector<Route> selected = selectRoutes(engine.state().allRoutes(), query);
    if (command == "FILTER") return Outcome{formatFilter(selected), false};
    ReportStats stats = summarize(
        static_cast<i64>(engine.state().allStations().size()), selected);
    return Outcome{{formatReport(stats)}, false};
  }
  throw CliError(Status::Unknown);
}

}  // namespace

int main() {
  ios::sync_with_stdio(false);
  Registry registry;
  JournalLog journal;
  OperationEngine engine(registry, journal);
  string line;
  while (getline(cin, line)) {
    try {
      LexResult parsed = parseLine(line);
      if (!parsed.hasCommand) continue;
      Outcome outcome = dispatch(parsed, engine);
      for (const string& output : outcome.lines) cout << output << '\n';
      if (outcome.stop) return 0;
    } catch (const CliError& error) {
      cout << "ERR " << statusCode(error.status()) << '\n';
    } catch (const exception&) {
      cout << "ERR ARG" << '\n';
    }
  }
  return 0;
}
