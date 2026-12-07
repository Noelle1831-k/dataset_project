#include "common.hpp"

using namespace std;
using namespace engine;

static bool is_color(const string &color) {
  return find(COLORS.begin(), COLORS.end(), color) != COLORS.end();
}

Node engine::make_node(const string &id, const string &label,
                       const string &color, int weight) {
  if (!is_identifier(id) || !is_label(label) || !is_color(color)) {
    throw CliError(Status::BadArg);
  }
  if (weight < MIN_WEIGHT || weight > MAX_WEIGHT) {
    throw CliError(Status::BadArg);
  }
  Node node;
  node.id = id;
  node.label = label;
  node.color = color;
  node.weight = weight;
  return node;
}

Edge engine::make_edge(const string &src, const string &dst,
                       const string &label, int weight) {
  if (!is_identifier(src) || !is_identifier(dst) || src == dst || !is_label(label)) {
    throw CliError(Status::BadArg);
  }
  if (weight < MIN_WEIGHT || weight > MAX_WEIGHT) {
    throw CliError(Status::BadArg);
  }
  Edge edge;
  edge.src = src;
  edge.dst = dst;
  edge.label = label;
  edge.weight = weight;
  return edge;
}

void engine::apply_update(Node &node, optional<string> label,
                          optional<string> color, optional<int> weight) {
  if (label.has_value() && !is_label(label.value())) {
    throw CliError(Status::BadArg);
  }
  if (color.has_value() && !is_color(color.value())) {
    throw CliError(Status::BadArg);
  }
  if (weight.has_value() &&
      (weight.value() < MIN_WEIGHT || weight.value() > MAX_WEIGHT)) {
    throw CliError(Status::BadArg);
  }
  if (label.has_value()) {
    node.label = label.value();
  }
  if (color.has_value()) {
    node.color = color.value();
  }
  if (weight.has_value()) {
    node.weight = weight.value();
  }
}
