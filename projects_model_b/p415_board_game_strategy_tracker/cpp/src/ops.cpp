#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine::ops {
static void requireSize(const vector<string> &args, size_t size) {
  if (args.size() != size) throw CliError("SYNTAX");
}

vector<string> init(Registry &registry, Journal &journal, const vector<string> &args) {
  requireSize(args, 4);
  string ident = lex::parseIdent(args[0]);
  Archetype archetype = lex::parseArchetype(args[1]);
  i64 risk = lex::parseInt(args[2], 0, 100);
  i64 focus = lex::parseInt(args[3], 0, 100);
  if (reg::find(registry, ident) != nullptr) throw CliError("EXISTS");
  Strategy strategy = dom::create(ident, archetype, risk, focus);
  reg::add(registry, strategy);
  jrn::reset(journal, ident, dom::snapshot(strategy));
  return {"OK INIT " + ident + " archetype=" + dom::archName(archetype) +
          " risk=" + to_string(risk) + " focus=" + to_string(focus)};
}

vector<string> move(Registry &registry, Journal &journal, const vector<string> &args) {
  requireSize(args, 4);
  string ident = lex::parseIdent(args[0]);
  Action action = lex::parseAction(args[1]);
  i64 tile = lex::parseInt(args[2], 0, 63);
  i64 value = lex::parseInt(args[3], 0, 50);
  Strategy *strategy = reg::find(registry, ident);
  if (strategy == nullptr) throw CliError("NOTFOUND");
  dom::applyMove(*strategy, action, tile, value);
  jrn::record(journal, ident, dom::snapshot(*strategy));
  return {"OK MOVE " + ident + " turn=" + to_string(strategy->moves) +
          " score=" + to_string(strategy->score) + " risk=" + to_string(strategy->risk) +
          " focus=" + to_string(strategy->focus)};
}

vector<string> undo(Registry &registry, Journal &journal, const vector<string> &args) {
  requireSize(args, 2);
  string ident = lex::parseIdent(args[0]);
  i64 count = lex::parseInt(args[1], 1, 10000);
  Strategy *strategy = reg::find(registry, ident);
  if (strategy == nullptr) throw CliError("NOTFOUND");
  if (strategy->moves == 0) throw CliError("EMPTY");
  if (count > strategy->moves) throw CliError("RANGE");
  dom::restore(*strategy, jrn::undo(journal, ident, count));
  return {"OK UNDO " + ident + " removed=" + to_string(count) +
          " moves=" + to_string(strategy->moves) + " score=" + to_string(strategy->score)};
}

vector<string> eval(const Registry &registry, const vector<string> &args) {
  requireSize(args, 1);
  string ident = lex::parseIdent(args[0]);
  const Strategy *strategy = reg::find(registry, ident);
  if (strategy == nullptr) throw CliError("NOTFOUND");
  return {"EVAL " + strategy->ident + " archetype=" + dom::archName(strategy->archetype) +
          " moves=" + to_string(strategy->moves) + " score=" + to_string(strategy->score) +
          " risk=" + to_string(strategy->risk) + " focus=" + to_string(strategy->focus) +
          " grade=" + dom::grade(strategy->score)};
}

vector<string> filter(const Registry &registry, const vector<string> &args) {
  FilterSpec spec = lex::parseFilter(args);
  vector<Strategy> rows = srch::filter(reg::values(registry), spec);
  vector<string> lines{"FILTER count=" + to_string(rows.size())};
  for (const Strategy &strategy : rows) {
    lines.push_back("ROW id=" + strategy.ident + " archetype=" + dom::archName(strategy.archetype) +
                    " score=" + to_string(strategy.score) + " moves=" + to_string(strategy.moves));
  }
  return lines;
}

vector<string> report(const Registry &registry, const vector<string> &args) {
  requireSize(args, 0);
  return met::report(registry);
}
}
