#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

static vector<string> deploy_command(Engine &engine, const Command &cmd) {
  ArgResult sector_raw = lex_require(cmd, "sector");
  if (!sector_raw.ok) return {sector_raw.error};
  ArgResult kind = lex_require(cmd, "type");
  if (!kind.ok) return {kind.error};
  ArgResult power_raw = lex_require(cmd, "power");
  if (!power_raw.ok) return {power_raw.error};
  bool sector_ok = false;
  char sector = dom_sector(sector_raw.value, sector_ok);
  if (!sector_ok || !dom_valid_type(kind.value))
    return {"ERR BAD_ARG key=" + string(sector_ok ? "type" : "sector")};
  IntResult power = lex_parse_int(power_raw.value, "power", 1, 999);
  if (!power.ok) return {power.error};
  OpsResult result = ops_deploy(engine, sector, kind.value, power.value);
  Alien *alien = result.alien;
  return {"OK DEPLOY id=" + to_string(alien->ident) + " sector=" + string(1, sector)
    + " type=" + kind.value + " power=" + to_string(power.value) + " hp="
    + to_string(alien->max_hp) + " max_hp=" + to_string(alien->max_hp)
    + " revision=" + to_string(result.revision)};
}

static vector<string> strike_command(Engine &engine, const Command &cmd) {
  ArgResult ident_raw = lex_require(cmd, "id");
  if (!ident_raw.ok) return {ident_raw.error};
  ArgResult weapon = lex_require(cmd, "weapon");
  if (!weapon.ok) return {weapon.error};
  IntResult ident = lex_parse_int(ident_raw.value, "id", 1, 2147483647LL);
  if (!ident.ok) return {ident.error};
  if (!dom_valid_weapon(weapon.value)) return {"ERR BAD_ARG key=weapon"};
  OpsResult result = ops_strike(engine, static_cast<int>(ident.value), weapon.value);
  if (!result.ok) return {result.error};
  Alien *alien = result.alien;
  return {"OK STRIKE id=" + to_string(ident.value) + " weapon=" + weapon.value
    + " damage=" + to_string(result.damage) + " hp=" + to_string(alien->hp)
    + " status=" + alien->status + " score_gain=" + to_string(result.gain)
    + " total_score=" + to_string(result.total) + " revision=" + to_string(result.revision)};
}

static vector<string> filter_command(Engine &engine, const Command &cmd) {
  FilterSpec spec;
  auto has = [&](const string &key) { return cmd.args.count(key) != 0; };
  if (has("sector")) {
    bool ok = false;
    spec.sector = dom_sector(cmd.args.at("sector"), ok);
    if (!ok) return {"ERR BAD_ARG key=sector"};
    spec.has_sector = true;
  }
  if (has("type")) {
    if (!dom_valid_type(cmd.args.at("type"))) return {"ERR BAD_ARG key=type"};
    spec.type = cmd.args.at("type"); spec.has_type = true;
  }
  if (has("status")) {
    spec.status = cmd.args.at("status");
    if (spec.status != "active" && spec.status != "down") return {"ERR BAD_ARG key=status"};
    spec.has_status = true;
  }
  IntResult low = lex_parse_int(has("min_power") ? cmd.args.at("min_power") : "0", "min_power", 0, 999);
  if (!low.ok) return {low.error};
  IntResult high = lex_parse_int(has("max_power") ? cmd.args.at("max_power") : "999", "max_power", 0, 999);
  if (!high.ok) return {high.error};
  IntResult top = lex_parse_int(has("top") ? cmd.args.at("top") : "10", "top", 1, 100);
  if (!top.ok) return {top.error};
  if (low.value > high.value) return {"ERR BAD_ARG key=min_power"};
  spec.min_power = static_cast<int>(low.value); spec.max_power = static_cast<int>(high.value);
  spec.top = static_cast<int>(top.value);
  ScanResult scan = srch_top(engine.state.registry, spec);
  vector<string> lines = {"FILTER matched=" + to_string(scan.matched) + " shown="
    + to_string(scan.chosen.size())};
  for (Alien *alien : scan.chosen) {
    lines.push_back("CONTACT id=" + to_string(alien->ident) + " sector=" + string(1, alien->sector)
      + " type=" + alien->kind + " power=" + to_string(alien->power) + " hp="
      + to_string(alien->hp) + " status=" + alien->status);
  }
  return lines;
}

static vector<string> run_command(Engine &engine, const Command &cmd, bool &stop) {
  vector<string> allowed;
  if (cmd.name == "INIT") allowed = {"base", "difficulty"};
  else if (cmd.name == "DEPLOY") allowed = {"sector", "type", "power"};
  else if (cmd.name == "STRIKE") allowed = {"id", "weapon"};
  else if (cmd.name == "ROLLBACK") allowed = {"steps"};
  else if (cmd.name == "FILTER") allowed = {"sector", "type", "status", "min_power", "max_power", "top"};
  else if (cmd.name == "REPORT" || cmd.name == "EXIT") allowed = {};
  else return {"ERR UNKNOWN_CMD"};
  string bad = lex_check_keys(cmd, allowed);
  if (!bad.empty()) return {bad};
  if (cmd.name == "EXIT") {
    stop = true;
    return {"OK EXIT revision=" + to_string(engine.state.revision)};
  }
  if (cmd.name == "INIT") {
    ArgResult base = lex_require(cmd, "base");
    if (!base.ok) return {base.error};
    string lower = base.value;
    for (char &ch : lower) ch = static_cast<char>(tolower(ch));
    bool valid = lower.size() >= 1 && lower.size() <= 16;
    for (char ch : lower) valid = valid && (isalnum(ch) || ch == '_');
    if (!valid) return {"ERR BAD_ARG key=base"};
    IntResult difficulty = lex_parse_int(cmd.args.count("difficulty") ? cmd.args.at("difficulty") : "",
                                        "difficulty", 1, 5);
    if (!difficulty.ok) return {difficulty.error};
    ops_initialize(engine, lower, static_cast<int>(difficulty.value));
    return {"OK INIT base=" + lower + " difficulty=" + to_string(difficulty.value) + " revision=0"};
  }
  if (!engine.state.initialized) return {"ERR NO_INIT"};
  if (cmd.name == "DEPLOY") return deploy_command(engine, cmd);
  if (cmd.name == "STRIKE") return strike_command(engine, cmd);
  if (cmd.name == "ROLLBACK") {
    IntResult steps = lex_parse_int(cmd.args.count("steps") ? cmd.args.at("steps") : "", "steps", 1, 10000);
    if (!steps.ok) return {steps.error};
    RollbackResult result = ops_rollback(engine, static_cast<int>(steps.value));
    if (!result.ok) return {result.error};
    return {"OK ROLLBACK steps=" + to_string(steps.value) + " revision=" + to_string(result.revision)
      + " active=" + to_string(result.active) + " total=" + to_string(result.total)
      + " score=" + to_string(result.score)};
  }
  if (cmd.name == "FILTER") return filter_command(engine, cmd);
  return met_report(engine.state);
}

}

int main() {
  Engine engine;
  string line;
  while (getline(cin, line)) {
    ParseResult parsed = lex_tokenize(line);
    if (parsed.empty) continue;
    if (!parsed.ok) { cout << parsed.error << "\n"; continue; }
    bool stop = false;
    vector<string> lines = run_command(engine, parsed.command, stop);
    for (const string &output : lines) cout << output << "\n";
    if (stop) break;
  }
  return 0;
}
