#include "common.hpp"

using namespace std;
using namespace engine;

static bool has_key(const Args &args, const string &key) {
  return args.count(key) != 0;
}

vector<string> OperationEngine::commit(const Registry &before,
                                       const vector<string> &lines) {
  journal.remember(before);
  return lines;
}

vector<string> OperationEngine::add(const Args &args) {
  require_args(args, {"id", "label", "color", "weight"}, {"id", "label"});
  string ident = read_id(args, "id");
  string label = read_label(args, "label");
  string color = read_enum(args, "color", COLORS, DEFAULT_COLOR);
  int weight = read_int(args, "weight", DEFAULT_NODE_WEIGHT, 0, 100);
  Registry before = registry.clone();
  registry.add_node(make_node(ident, label, color, weight));
  return commit(before, {"OK ADD id=" + ident});
}

vector<string> OperationEngine::link(const Args &args) {
  require_args(args, {"src", "dst", "label", "weight"}, {"src", "dst", "label"});
  string src = read_id(args, "src");
  string dst = read_id(args, "dst");
  string label = read_label(args, "label");
  int weight = read_int(args, "weight", DEFAULT_LINK_WEIGHT, 0, 100);
  Registry before = registry.clone();
  registry.add_edge(make_edge(src, dst, label, weight));
  return commit(before, {"OK LINK src=" + src + " dst=" + dst + " weight=" +
                                 to_string(weight)});
}

vector<string> OperationEngine::update(const Args &args) {
  require_args(args, {"id", "label", "color", "weight"}, {"id"});
  if (!has_key(args, "label") && !has_key(args, "color") && !has_key(args, "weight")) {
    throw CliError(Status::BadArg);
  }
  string ident = read_id(args, "id");
  auto found = registry.nodes.find(ident);
  if (found == registry.nodes.end()) {
    throw CliError(Status::NotFound);
  }
  optional<string> label;
  optional<string> color;
  optional<int> weight;
  if (has_key(args, "label")) {
    label = read_label(args, "label");
  }
  if (has_key(args, "color")) {
    color = read_enum(args, "color", COLORS, nullopt);
  }
  if (has_key(args, "weight")) {
    weight = read_int(args, "weight", nullopt, 0, 100);
  }
  Registry before = registry.clone();
  apply_update(found->second, label, color, weight);
  return commit(before, {"OK UPDATE id=" + ident});
}

vector<string> OperationEngine::remove(const Args &args) {
  require_args(args, {"id"}, {"id"});
  string ident = read_id(args, "id");
  Registry before = registry.clone();
  int removed = registry.remove_node(ident);
  return commit(before, {"OK REMOVE id=" + ident + " edges=" + to_string(removed)});
}

vector<string> OperationEngine::rollback(const Args &args) {
  require_args(args, {"steps"}, {"steps"});
  int steps = read_int(args, "steps", nullopt, 1, 1000);
  if (journal.available() == 0) {
    throw CliError(Status::Empty);
  }
  journal.rollback(registry, steps);
  return {"OK ROLLBACK steps=" + to_string(steps)};
}
