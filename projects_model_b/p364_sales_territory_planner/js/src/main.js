"use strict";

const fs = require("fs");
const { LexError, normalizeCode, parseIntArg, parsePairs, splitTokens } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations, REGISTER_KEYS, UPDATE_KEYS, ROLLBACK_KEYS } = require("./ops");
const { rankEntities, renderLeaderboard } = require("./search");
const { evaluateReport, renderReport } = require("./metrics");

const LEADERBOARD_KEYS = ["k", "region", "segment", "product", "min_score"];

function resolveLeaderboard(engine, pairs) {
  const limit = parseIntArg(pairs.k === undefined ? "5" : pairs.k, 1, 100);
  const filters = {};
  for (const key of ["region", "segment", "product"]) {
    if (pairs[key] !== undefined) filters[key] = normalizeCode(pairs[key]);
  }
  if (pairs.min_score !== undefined) {
    filters.minScore = parseIntArg(pairs.min_score, 0, 10000);
  }
  const rows = rankEntities(engine.registry, filters, limit);
  if (rows.length === 0) throw new LexError("EMPTY");
  return renderLeaderboard(rows);
}

function route(engine, tokens) {
  const verb = tokens[0].toUpperCase();
  if (verb === "EXIT" || verb === "QUIT") {
    if (tokens.length !== 1) throw new LexError("SYNTAX");
    return null;
  }
  if (verb === "REGISTER") return engine.register(parsePairs(tokens.slice(1), REGISTER_KEYS));
  if (verb === "UPDATE") return engine.update(parsePairs(tokens.slice(1), UPDATE_KEYS));
  if (verb === "REMOVE") return engine.remove(parsePairs(tokens.slice(1), ["id"]));
  if (verb === "ROLLBACK") return engine.rollback(parsePairs(tokens.slice(1), ROLLBACK_KEYS));
  if (verb === "LEADERBOARD") {
    return resolveLeaderboard(engine, parsePairs(tokens.slice(1), LEADERBOARD_KEYS));
  }
  if (verb === "REPORT") {
    if (tokens.length !== 1) throw new LexError("SYNTAX");
    return renderReport(evaluateReport(engine.registry.entities(), engine.historyDepth()));
  }
  throw new LexError("SYNTAX");
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperations(registry, journal);
  engine.registry = registry;
  const input = fs.readFileSync(0, "utf8");
  const output = [];
  for (const line of input.split(/\r?\n/)) {
    if (line.trim().length === 0) continue;
    try {
      const response = route(engine, splitTokens(line));
      if (response === null) break;
      output.push(response);
    } catch (error) {
      output.push(`ERR ${error && error.code ? error.code : "SYNTAX"}`);
    }
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
}

main();
