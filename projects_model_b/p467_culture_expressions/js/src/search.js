"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

function rankCompare(left, right) {
  const scoreOrder = right.score - left.score;
  if (scoreOrder !== 0) return scoreOrder;
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function filterExpressions(store, args) {
  if (lexer.hasUnknown(args, ["kind", "region", "status", "min_score", "max_score"])) return ["ERR ARG"];
  if (args.kind !== undefined && !domain.KINDS.includes(args.kind)) return ["ERR ARG"];
  const region = lexer.readText(args, "region", 16, false, null);
  if (region.code) return ["ERR " + region.code];
  const status = lexer.readText(args, "status", 8, false, null);
  if (status.code) return ["ERR " + status.code];
  if (status.value !== null && !domain.STATUSES.includes(status.value)) return ["ERR ARG"];
  const low = lexer.toInt(args.min_score, 0, 10000, 0);
  if (low.code) return ["ERR " + low.code];
  const high = lexer.toInt(args.max_score, 0, 10000, 10000);
  if (high.code) return ["ERR " + high.code];
  if (low.value > high.value) return ["ERR RANGE"];
  const chosen = store.ordered().filter((expr) => {
    if (args.kind !== undefined && expr.kind !== args.kind) return false;
    if (region.value !== null && expr.region !== region.value) return false;
    if (status.value !== null && expr.status !== status.value) return false;
    return expr.score >= low.value && expr.score <= high.value;
  });
  chosen.sort(rankCompare);
  return [`FILTER COUNT=${chosen.length}`].concat(chosen.map(domain.expressionLine));
}

function leaderboard(store, args) {
  if (lexer.hasUnknown(args, ["k", "kind", "region"])) return ["ERR ARG"];
  const k = lexer.toInt(args.k, 1, 100, 5);
  if (k.code) return ["ERR " + k.code];
  if (args.kind !== undefined && !domain.KINDS.includes(args.kind)) return ["ERR ARG"];
  const region = lexer.readText(args, "region", 16, false, null);
  if (region.code) return ["ERR " + region.code];
  const chosen = store.ordered().filter((expr) => expr.status === "active" &&
    (args.kind === undefined || expr.kind === args.kind) &&
    (region.value === null || expr.region === region.value));
  chosen.sort(rankCompare);
  const top = chosen.slice(0, k.value);
  const lines = [`LEADERBOARD COUNT=${top.length}`];
  top.forEach((expr, index) => {
    lines.push(`RANK ${index + 1} id=${expr.id} score=${expr.score} kind=${expr.kind} region=${expr.region}`);
  });
  return lines;
}

module.exports = { rankCompare, filterExpressions, leaderboard };
