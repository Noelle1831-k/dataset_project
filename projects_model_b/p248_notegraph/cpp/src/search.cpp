#include "common.hpp"

using namespace std;
using namespace engine;

static bool matches(const Node &node, const optional<string> &color,
                    int low, int high) {
  if (color.has_value() && node.color != color.value()) {
    return false;
  }
  return node.weight >= low && node.weight <= high;
}

vector<string> engine::filter_nodes(const Registry &registry, const Args &args) {
  require_args(args, {"color", "min_weight", "max_weight", "sort", "order", "limit"});
  optional<string> color;
  if (args.count("color") != 0) {
    color = read_enum(args, "color", COLORS, nullopt);
  }
  int low = read_int(args, "min_weight", 0, 0, 100);
  int high = read_int(args, "max_weight", 100, 0, 100);
  string sort_key = read_enum(args, "sort", {"id", "weight"}, "id");
  string order = read_enum(args, "order", {"asc", "desc"}, "asc");
  int limit = read_int(args, "limit", 20, 1, 100);
  if (low > high) {
    throw CliError(Status::BadArg);
  }
  vector<const Node *> found;
  for (const auto &entry : registry.nodes) {
    if (matches(entry.second, color, low, high)) {
      found.push_back(&entry.second);
    }
  }
  sort(found.begin(), found.end(), [&](const Node *left, const Node *right) {
    if (sort_key == "weight" && left->weight != right->weight) {
      return order == "desc" ? left->weight > right->weight
                             : left->weight < right->weight;
    }
    if (sort_key == "id" && order == "desc") {
      return left->id > right->id;
    }
    return left->id < right->id;
  });
  int total = static_cast<int>(found.size());
  int shown = min(total, limit);
  vector<string> lines;
  lines.push_back("OK FILTER total=" + to_string(total) + " shown=" + to_string(shown));
  for (int index = 0; index < shown; ++index) {
    const Node &node = *found[static_cast<size_t>(index)];
    lines.push_back("NODE id=" + node.id + " label=" + node.label +
                    " color=" + node.color + " weight=" + to_string(node.weight));
  }
  return lines;
}
