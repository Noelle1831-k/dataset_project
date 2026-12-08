"use strict";

const fs = require("fs");
const domain = require("./domain");
const { commandOf, decodeInt, splitLine, tokenCount } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const search = require("./search");
const metrics = require("./metrics");

function runFilter(tokens, registry) {
  if (!tokenCount(tokens, 4)) {
    return ["ERR SYNTAX"];
  }
  const role = tokens[1];
  if (role !== "ALL" && !domain.isRole(role)) {
    return ["ERR BAD_ARG"];
  }
  const minPower = decodeInt(tokens[2], 0, 100);
  const maxCost = decodeInt(tokens[3], 0, 999);
  if (minPower === undefined || maxCost === undefined) {
    return ["ERR BAD_ARG"];
  }
  return metrics.renderFilter(search.filterEntries(registry, role, minPower, maxCost));
}

function runLeaderboard(tokens, registry) {
  if (!tokenCount(tokens, 2)) {
    return ["ERR SYNTAX"];
  }
  const limit = decodeInt(tokens[1], 1, 1000);
  if (limit === undefined) {
    return ["ERR BAD_ARG"];
  }
  return metrics.renderLeaderboard(search.leaderboardEntries(registry, limit));
}

function runRecommend(tokens, registry) {
  if (!tokenCount(tokens, 2)) {
    return ["ERR SYNTAX"];
  }
  const budget = decodeInt(tokens[1], 1, domain.MAX_BUDGET);
  if (budget === undefined) {
    return ["ERR BAD_ARG"];
  }
  return metrics.renderRecommendation(search.recommendParty(registry, budget));
}

function dispatch(tokens, registry, engine) {
  const command = commandOf(tokens);
  switch (command) {
    case "REGISTER": return engine.register(tokens);
    case "UPDATE": return engine.update(tokens);
    case "REMOVE": return engine.remove(tokens);
    case "ROLLBACK": return engine.rollback(tokens);
    case "FILTER": return runFilter(tokens, registry);
    case "LEADERBOARD": return runLeaderboard(tokens, registry);
    case "RECOMMEND": return runRecommend(tokens, registry);
    case "REPORT":
      return tokenCount(tokens, 1) ? [metrics.renderReport(registry)] : ["ERR SYNTAX"];
    default: return ["ERR SYNTAX"];
  }
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split(/\r?\n/)) {
    const tokens = splitLine(raw);
    if (tokens.length === 0) {
      continue;
    }
    const command = commandOf(tokens);
    if (command === "EXIT" || command === "QUIT") {
      if (!tokenCount(tokens, 1)) {
        console.log("ERR SYNTAX");
        continue;
      }
      break;
    }
    const lines = dispatch(tokens, registry, engine);
    for (const line of lines) {
      console.log(line);
    }
  }
}

if (require.main === module) {
  main();
}

module.exports = { main, dispatch, runFilter, runLeaderboard, runRecommend };
