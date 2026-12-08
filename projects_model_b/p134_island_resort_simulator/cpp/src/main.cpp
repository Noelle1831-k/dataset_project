#include "common.hpp"
using namespace std;
using namespace engine;

static Result fail(const string &error) { return Result{{}, error, false}; }

Result report(Operations &app, Journal &journal, const map<string, string> &args) {
  string err = requireKeys(args, {"mode"});
  if (!err.empty()) return fail(err);
  string mode = args.at("mode");
  if (mode == "state" || mode == "stats") {
    err = onlyKeys(args, {"mode"});
    if (!err.empty()) return fail(err);
    if (mode == "state") {
      const State &state = app.state;
      string line = "STATE budget=" + to_string(state.budget) + " target=" + to_string(state.target) + " reputation=" + to_string(state.reputation) + " ticks=" + to_string(state.ticks) + " facilities=" + to_string(app.registry.count()) + " guests=" + to_string(state.guests) + " revenue=" + to_string(state.revenue) + " version=" + to_string(journal.version()) + " status=" + statusOf(state);
      return Result{{line}, "", false};
    }
    return Result{{formatStats(app.registry.all())}, "", false};
  }
  if (mode == "top") {
    err = onlyKeys(args, {"mode", "kind", "limit", "sort"});
    if (!err.empty()) return fail(err);
    string kind = args.count("kind") ? args.at("kind") : "all";
    if (!validKind(kind)) return fail("KIND");
    string sortKey = args.count("sort") ? args.at("sort") : "appeal";
    if (!validSort(sortKey)) return fail("ARG");
    i64 limit = 3;
    if (!parseInt(args.count("limit") ? args.at("limit") : "3", 0, 100, limit, err)) return fail(err);
    return Result{renderTop(select(app.registry.all(), kind, sortKey, limit)), "", false};
  }
  return fail("ARG");
}

Result handle(Operations &app, Journal &journal, const string &cmd, const map<string, string> &args) {
  if (cmd == "EXIT" || cmd == "QUIT") return args.empty() ? Result{{}, "", true} : Result{{"ERR ARG"}, "", false};
  if (cmd == "INIT") {
    Result result = app.init(args);
    if (!result.error.empty()) return Result{{"ERR " + result.error}, "", false};
    journal.reset(capture(app.state, app.registry));
    return result;
  }
  if (!app.ready) return Result{{"ERR INIT"}, "", false};
  Result result;
  if (cmd == "REPORT") result = report(app, journal, args);
  else if (cmd == "ROLLBACK") result = app.rollback(journal, args);
  else if (cmd == "BUILD") result = app.build(args);
  else if (cmd == "UPDATE") result = app.update(args);
  else if (cmd == "REMOVE") result = app.remove(args);
  else if (cmd == "TICK") result = app.tick(args);
  else return Result{{"ERR UNKNOWN"}, "", false};
  if (!result.error.empty()) return Result{{"ERR " + result.error}, "", false};
  if (cmd == "BUILD" || cmd == "UPDATE" || cmd == "REMOVE" || cmd == "TICK") journal.record(capture(app.state, app.registry));
  return result;
}

int main() {
  Operations app;
  Journal journal;
  string raw;
  while (getline(cin, raw)) {
    Parsed parsed = parseLine(raw);
    if (!parsed.ok) { cout << "ERR " << parsed.error << "\n"; continue; }
    if (parsed.cmd.empty()) continue;
    Result result = handle(app, journal, parsed.cmd, parsed.args);
    for (const string &line : result.lines) cout << line << "\n";
    if (result.stop) break;
  }
  return 0;
}
