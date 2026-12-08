"use strict";
// Predicate filtering, deterministic multi-key ordering and top-K reports.
const lexer = require("./lexer");
const metrics = require("./metrics");
const { compareIds } = require("./registry");

const SCOPES = ["all", "active", "ko"];
const SORTS = ["id", "score", "hp"];

function selectByScope(fighters, scope) {
  if (scope === "all") return fighters.slice();
  return fighters.filter((fighter) => fighter.status === scope);
}

function orderFighters(fighters, sortKey) {
  const sorted = fighters.slice();
  if (sortKey === "score") {
    sorted.sort((a, b) => (b.score - a.score) || compareIds(a.id, b.id));
  } else if (sortKey === "hp") {
    sorted.sort((a, b) => (b.hp - a.hp) || compareIds(a.id, b.id));
  } else {
    sorted.sort((a, b) => compareIds(a.id, b.id));
  }
  return sorted;
}

function report(registry, args) {
  lexer.requireKeys(args, ["id", "scope", "sort", "limit"], []);
  let scope = lexer.readText(args, "scope", "all");
  const sortKey = lexer.readText(args, "sort", "id");
  if (!SCOPES.includes(scope)) throw new lexer.CommandError("BAD_ARG", "scope");
  if (!SORTS.includes(sortKey)) throw new lexer.CommandError("BAD_ARG", "sort");
  const limit = lexer.readInt(args, "limit", 1, 32, 32);
  let selected;
  if (args.id !== undefined) {
    if (args.scope !== undefined || args.sort !== undefined || args.limit !== undefined) {
      throw new lexer.CommandError("BAD_ARG", "id_combination");
    }
    if (!lexer.validId(args.id)) throw new lexer.CommandError("BAD_ARG", "id");
    const one = registry.find(args.id);
    if (one === null) throw new lexer.CommandError("NOT_FOUND");
    selected = [one];
    scope = "id";
  } else {
    selected = selectByScope(registry.all(), scope);
  }
  const summarySet = orderFighters(selected, sortKey);
  const shown = summarySet.slice(0, limit);
  const lines = [`REPORT count=${shown.length} scope=${scope} sort=${sortKey}`];
  for (const fighter of shown) lines.push(fighter.line ? fighter.line() : fighterLine(fighter));
  lines.push(metrics.summaryLine(summarySet));
  return lines;
}

function fighterLine(fighter) {
  return require("./domain").fighterLine(fighter);
}

module.exports = { report, selectByScope, orderFighters, SCOPES, SORTS };
