"use strict";

const { fail, parseIdent, parseOptions, parseUnsigned } = require("./lexer");
const { MIN_COMPLEXITY, MAX_COMPLEXITY, compareText, nodeLine, parseKind } = require("./domain");
const { summaryLine } = require("./metrics");

const IMPACT_USAGE = "IMPACT id [depth=...]";
const SORT_FIELDS = ["id", "complexity", "deps", "fanout"];

function scanImpact(registry, tokens) {
  if (tokens.length !== 1 && tokens.length !== 2) {
    fail("ARGS", IMPACT_USAGE);
  }
  const ident = parseIdent(tokens[0]);
  registry.get(ident);
  let depth = 3;
  if (tokens.length === 2) {
    const options = parseOptions([tokens[1]], ["depth"]);
    depth = parseUnsigned(options.depth, 0, 10, "depth");
  }
  const visited = new Set([ident]);
  let frontier = registry.directDependents(ident);
  let distance = 1;
  const hits = [];
  for (const dep of frontier) {
    visited.add(dep);
    hits.push({ distance, ident: dep });
  }
  while (frontier.length > 0 && distance < depth) {
    const following = [];
    for (const current of frontier) {
      for (const dep of registry.directDependents(current)) {
        if (!visited.has(dep)) {
          visited.add(dep);
          hits.push({ distance: distance + 1, ident: dep });
          following.push(dep);
        }
      }
    }
    frontier = following;
    distance += 1;
  }
  hits.sort((left, right) => left.distance - right.distance || compareText(left.ident, right.ident));
  const selected = hits.filter((hit) => hit.distance <= depth);
  const lines = [`OK IMPACT id=${ident} depth=${depth} count=${selected.length}`];
  for (const hit of selected) {
    const node = registry.get(hit.ident);
    lines.push(`HIT ${hit.distance} id=${node.ident} complexity=${node.complexity}`);
  }
  return lines;
}

function sortKey(node, field, registry) {
  if (field === "complexity") {
    return (left, right) => right.complexity - left.complexity || compareText(left.ident, right.ident);
  }
  if (field === "deps") {
    return (left, right) => right.deps.length - left.deps.length || compareText(left.ident, right.ident);
  }
  if (field === "fanout") {
    return (left, right) => registry.directDependents(right.ident).length -
      registry.directDependents(left.ident).length || compareText(left.ident, right.ident);
  }
  return (left, right) => compareText(left.ident, right.ident);
}

function filterNodes(registry, tokens) {
  const options = parseOptions(tokens, ["kind", "min", "max", "sort", "limit"]);
  const kind = Object.prototype.hasOwnProperty.call(options, "kind") ? parseKind(options.kind) : null;
  const low = Object.prototype.hasOwnProperty.call(options, "min")
    ? parseUnsigned(options.min, MIN_COMPLEXITY, MAX_COMPLEXITY, "min") : MIN_COMPLEXITY;
  const high = Object.prototype.hasOwnProperty.call(options, "max")
    ? parseUnsigned(options.max, MIN_COMPLEXITY, MAX_COMPLEXITY, "max") : MAX_COMPLEXITY;
  if (low > high) {
    fail("RANGE", "min>max");
  }
  const order = options.sort || "id";
  if (!SORT_FIELDS.includes(order)) {
    fail("ARGS", "sort=" + order);
  }
  const limit = Object.prototype.hasOwnProperty.call(options, "limit")
    ? parseUnsigned(options.limit, 0, 1000, "limit") : null;
  const matched = registry.allNodes().filter((node) => {
    if (kind !== null && node.kind !== kind) {
      return false;
    }
    return low <= node.complexity && node.complexity <= high;
  });
  matched.sort(sortKey(null, order, registry));
  const values = matched.map((node) => node.complexity);
  const shown = limit === null ? matched : matched.slice(0, limit);
  const lines = [summaryLine(matched.length, shown.length, values)];
  for (const node of shown) {
    lines.push(nodeLine(node, registry.directDependents(node.ident).length));
  }
  return lines;
}

module.exports = { scanImpact, filterNodes };
