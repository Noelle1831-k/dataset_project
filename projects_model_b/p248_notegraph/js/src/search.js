"use strict";

const { CliError, readInt, readEnum, requireArgs } = require("./lexer");
const { COLORS } = require("./domain");

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function matches(node, color, low, high) {
  if (color !== null && node.color !== color) {
    return false;
  }
  return node.weight >= low && node.weight <= high;
}

function filterNodes(registry, args) {
  requireArgs(args, ["color", "min_weight", "max_weight", "sort", "order", "limit"]);
  const color = Object.prototype.hasOwnProperty.call(args, "color")
    ? readEnum(args, "color", COLORS, null) : null;
  const low = readInt(args, "min_weight", 0, 0, 100);
  const high = readInt(args, "max_weight", 100, 0, 100);
  const sortKey = readEnum(args, "sort", ["id", "weight"], "id");
  const order = readEnum(args, "order", ["asc", "desc"], "asc");
  const limit = readInt(args, "limit", 20, 1, 100);
  if (low > high) {
    throw new CliError("BAD_ARG");
  }
  const found = Array.from(registry.nodes.values())
    .filter((node) => matches(node, color, low, high));
  found.sort((left, right) => {
    let difference = 0;
    if (sortKey === "weight") {
      difference = order === "desc" ? right.weight - left.weight : left.weight - right.weight;
    }
    if (difference !== 0) {
      return difference;
    }
    return order === "desc" && sortKey === "id"
      ? compareIds(right.id, left.id) : compareIds(left.id, right.id);
  });
  const total = found.length;
  const shown = found.slice(0, limit);
  const lines = [`OK FILTER total=${total} shown=${shown.length}`];
  for (const node of shown) {
    lines.push(`NODE id=${node.id} label=${node.label} color=${node.color} weight=${node.weight}`);
  }
  return lines;
}

module.exports = { compareIds, matches, filterNodes };
