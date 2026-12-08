#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

static string opt_i64(const unordered_map<string, string> &params,
                      const string &name, i64 fallback, i64 &out) {
  auto it = params.find(name);
  if (it == params.end()) {
    out = fallback;
    return "";
  }
  if (!lex_i64(it->second, out)) {
    return "SYNTAX";
  }
  return "";
}

static string req_i64(const unordered_map<string, string> &params,
                      const string &name, i64 &out) {
  auto it = params.find(name);
  if (it == params.end()) {
    return "MISSING_ARG";
  }
  if (!lex_i64(it->second, out)) {
    return "SYNTAX";
  }
  return "";
}

static int handle_init(Engine &engine, const unordered_map<string, string> &params,
                       vector<string> &lines) {
  i64 cash = 0;
  i64 revenue = 0;
  i64 opex = 0;
  string code = req_i64(params, "cash", cash);
  if (code.empty()) {
    code = req_i64(params, "revenue", revenue);
  }
  if (code.empty()) {
    code = req_i64(params, "opex", opex);
  }
  if (!code.empty()) {
    lines.push_back(fmt_err(code));
    return 0;
  }
  const Status status = engine.init(cash, revenue, opex);
  if (status != Status::Ok) {
    lines.push_back(fmt_err(status_code(status)));
    return 0;
  }
  lines.push_back(fmt_init(engine.company()));
  return 0;
}

static int handle_act(Engine &engine, const unordered_map<string, string> &params,
                      vector<string> &lines) {
  auto kind = params.find("kind");
  auto amount = params.find("amount");
  if (kind == params.end() || amount == params.end()) {
    lines.push_back(fmt_err("MISSING_ARG"));
    return 0;
  }
  i64 value = 0;
  if (!lex_i64(amount->second, value)) {
    lines.push_back(fmt_err("SYNTAX"));
    return 0;
  }
  const Status status = engine.act(kind->second, value);
  if (status != Status::Ok) {
    lines.push_back(fmt_err(status_code(status)));
    return 0;
  }
  lines.push_back(fmt_act(engine));
  return 0;
}

static int handle_query(Engine &engine, const unordered_map<string, string> &params,
                        vector<string> &lines) {
  QueryOptions options;
  auto kind = params.find("kind");
  if (kind != params.end()) {
    ActionKind parsed = ActionKind::Invest;
    if (!dom_kind_of(kind->second, parsed)) {
      lines.push_back(fmt_err("UNKNOWN_KIND"));
      return 0;
    }
    options.has_kind = true;
    options.kind = parsed;
  }
  string code = opt_i64(params, "min", 0, options.low);
  if (code.empty()) {
    options.has_low = params.find("min") != params.end();
    code = opt_i64(params, "max", 0, options.high);
    options.has_high = params.find("max") != params.end();
  }
  if (code.empty()) {
    code = opt_i64(params, "limit", 0, options.limit);
  }
  if (!code.empty()) {
    lines.push_back(fmt_err(code));
    return 0;
  }
  if (options.limit < 0 || options.limit > 1000) {
    lines.push_back(fmt_err("RANGE"));
    return 0;
  }
  auto sort = params.find("sort");
  if (sort != params.end()) {
    options.mode = lex_lower(sort->second);
  }
  if (options.mode != "id" && options.mode != "amount" && options.mode != "top") {
    lines.push_back(fmt_err("SYNTAX"));
    return 0;
  }
  auto status = params.find("status");
  if (status != params.end()) {
    options.status = lex_lower(status->second);
  }
  if (options.status != "ok" && options.status != "void" && options.status != "all") {
    lines.push_back(fmt_err("SYNTAX"));
    return 0;
  }
  size_t count = 0;
  const vector<const Action *> rows = srch_run(engine.registry(), options, count);
  const vector<string> rendered = fmt_query(rows, count);
  lines.insert(lines.end(), rendered.begin(), rendered.end());
  return 0;
}

static int handle_command(Engine &engine, const string &command,
                          const unordered_map<string, string> &params,
                          vector<string> &lines) {
  if (command == "INIT") {
    return handle_init(engine, params, lines);
  }
  if (!engine.ready()) {
    lines.push_back(fmt_err("NOT_INIT"));
    return 0;
  }
  if (command == "ACT") {
    return handle_act(engine, params, lines);
  }
  i64 count = 1;
  if (command == "STEP" || command == "UNDO") {
    string code = opt_i64(params, "n", 1, count);
    if (!code.empty()) {
      lines.push_back(fmt_err(code));
      return 0;
    }
    const Status status = command == "STEP" ? engine.step(count) : engine.undo(count);
    if (status != Status::Ok) {
      lines.push_back(fmt_err(status_code(status)));
      return 0;
    }
    lines.push_back(command == "STEP" ? fmt_step(engine.company()) : fmt_undo(engine));
    return 0;
  }
  if (command == "QUERY") {
    return handle_query(engine, params, lines);
  }
  if (command == "STATS") {
    lines.push_back(fmt_stats(met_compute(engine.registry())));
    return 0;
  }
  if (command == "REPORT") {
    const Status status = engine.report();
    if (status != Status::Ok) {
      lines.push_back(fmt_err(status_code(status)));
      return 0;
    }
    const vector<string> rendered = fmt_report(engine);
    lines.insert(lines.end(), rendered.begin(), rendered.end());
    return 0;
  }
  lines.push_back(fmt_err("UNKNOWN_CMD"));
  return 0;
}

int handle_line(Engine &engine, const vector<Token> &tokens,
                vector<string> &lines) {
  string command;
  unordered_map<string, string> params;
  lex_args(tokens, command, params);
  if (command.empty()) {
    lines.push_back(fmt_err("SYNTAX"));
    return 0;
  }
  if (command == "EXIT" || command == "QUIT") {
    return 1;
  }
  handle_command(engine, command, params, lines);
  return 0;
}

int run_cli(istream &in, ostream &out) {
  Engine engine;
  string line;
  vector<string> lines;
  while (getline(in, line)) {
    const vector<Token> tokens = lex_split(line);
    if (tokens.empty()) {
      continue;
    }
    int stop = 0;
    try {
      stop = handle_line(engine, tokens, lines);
    } catch (...) {
      lines.push_back(fmt_err("SYNTAX"));
    }
    for (const string &row : lines) {
      out << row << '\n';
    }
    lines.clear();
    if (stop != 0) {
      break;
    }
  }
  return 0;
}

}  // namespace engine

int main() {
  return engine::run_cli(cin, cout);
}
