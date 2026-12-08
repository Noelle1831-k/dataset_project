#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string upper_text(string text) {
  for (char &ch : text) {
    ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  }
  return text;
}

string lower_text(string text) {
  for (char &ch : text) {
    ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
  }
  return text;
}

vector<string> dispatch(Engine &engine, const ParseLine &line, bool &stop) {
  const vector<string> none;
  const string &cmd = line.cmd;
  if (cmd == "EXIT" || cmd == "QUIT") {
    lex_check(line, none, none);
    stop = true;
    return {"BYE timers=" + to_string(reg_size(engine.registry))};
  }
  if (cmd == "REGISTER") {
    const vector<string> order = {"id", "phase", "turns", "budget", "alert"};
    lex_check(line, order, order);
    string ident = lex_name(line, "id", 16);
    string phase = lex_name(line, "phase", 12);
    i64 turns = lex_int(line, "turns", 1, 99);
    i64 budget = lex_int(line, "budget", 1, 86400);
    i64 alert = lex_int(line, "alert", 1, budget);
    return ops_register(engine, ident, phase, turns, budget, alert);
  }
  if (cmd == "TICK") {
    const vector<string> keys = {"id", "sec"};
    lex_check(line, keys, keys);
    string ident = lex_name(line, "id", 16);
    i64 seconds = lex_int(line, "sec", 1, 86400);
    return ops_tick(engine, ident, seconds);
  }
  if (cmd == "HOLD") {
    lex_check(line, {"id"}, {"id"});
    return ops_hold(engine, lex_name(line, "id", 16));
  }
  if (cmd == "RESUME") {
    lex_check(line, {"id"}, {"id"});
    return ops_resume(engine, lex_name(line, "id", 16));
  }
  if (cmd == "NEXT") {
    lex_check(line, {"id"}, {"id"});
    return ops_next(engine, lex_name(line, "id", 16));
  }
  if (cmd == "ROLLBACK") {
    lex_check(line, {"n"}, {"n"});
    return ops_rollback(engine, lex_int(line, "n", 1, 10000));
  }
  if (cmd == "FILTER") {
    lex_check(line, {"phase", "state", "alert"}, none);
    string phase;
    if (lex_has(line, "phase")) {
      phase = lex_name(line, "phase", 12);
    }
    string state;
    if (lex_has(line, "state")) {
      string raw = lex_value(line, "state");
      state = upper_text(raw);
      if (state != kActive && state != kPaused && state != kFinished) {
        fail(Status::BadArg, "state=" + raw);
      }
    }
    string band;
    if (lex_has(line, "alert")) {
      string raw = lex_value(line, "alert");
      band = lower_text(raw);
      if (band != "yes" && band != "no") {
        fail(Status::BadArg, "alert=" + raw);
      }
    }
    return ops_filter(engine, phase, state, band);
  }
  if (cmd == "RANK") {
    lex_check(line, {"k", "phase"}, none);
    i64 limit = lex_has(line, "k") ? lex_int(line, "k", 1, 50) : 10;
    string phase;
    if (lex_has(line, "phase")) {
      phase = lex_name(line, "phase", 12);
    }
    return ops_rank(engine, limit, phase);
  }
  if (cmd == "REPORT") {
    lex_check(line, {"id"}, {"id"});
    return ops_report(engine, lex_name(line, "id", 16));
  }
  if (cmd == "STATS") {
    lex_check(line, none, none);
    return ops_stats(engine);
  }
  fail(Status::Syntax, "cmd=" + cmd);
}

int run(istream &input, ostream &output) {
  Engine engine;
  string raw;
  while (getline(input, raw)) {
    string line = lex_trim(raw);
    if (line.empty() || line[0] == '#') {
      continue;
    }
    try {
      ParseLine parsed = lex_parse(line);
      bool stop = false;
      vector<string> lines = dispatch(engine, parsed, stop);
      for (const string &text : lines) {
        output << text << '\n';
      }
      if (stop) {
        break;
      }
    } catch (const CliError &err) {
      output << "ERR " << status_name(err.code);
      if (!err.detail.empty()) {
        output << ' ' << err.detail;
      }
      output << '\n';
    }
  }
  return 0;
}

}  // namespace

int main() {
  ios::sync_with_stdio(false);
  return run(cin, cout);
}
