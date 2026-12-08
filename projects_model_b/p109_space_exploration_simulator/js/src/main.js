"use strict";

const fs = require("fs");
const {
  FIELD_LIMITS, SEARCH_OPS, resolveField,
} = require("./domain");
const { parseIdentifier, parseInteger, resolveChoice,
  tokenize } = require("./lexer");
const { createJournal } = require("./journal");
const { renderReport } = require("./metrics");
const { createOperations } = require("./ops");
const { createRegistry } = require("./registry");
const { filterPlanets, rankLeaderboard } = require("./search");

const SEARCH_FIELDS = Object.keys(FIELD_LIMITS).concat(["score"]);

function handleSearch(tokens, registry) {
  if (tokens[0] === "FILTER") {
    if (tokens.length !== 4) return ["ERR ARG"];
    const field = resolveChoice(tokens[1], SEARCH_FIELDS);
    const op = resolveChoice(tokens[2], SEARCH_OPS);
    if (field === null || op === null) return ["ERR SYNTAX"];
    const parsed = parseInteger(tokens[3], 0, 2000);
    if (!parsed.ok) return ["ERR " + parsed.error];
    const rows = filterPlanets(registry, field, op, parsed.value);
    let line = "OK FILTER " + rows.length;
    for (const planet of rows) line += " " + planet.pid;
    return [line];
  }
  if (tokens.length !== 3) return ["ERR ARG"];
  const field = resolveChoice(tokens[1], SEARCH_FIELDS);
  if (field === null) return ["ERR SYNTAX"];
  const parsed = parseInteger(tokens[2], 1, 20);
  if (!parsed.ok) return ["ERR " + parsed.error];
  const rows = rankLeaderboard(registry, field, parsed.value);
  let line = "OK LEADERBOARD " + rows.length;
  for (const planet of rows) {
    line += " " + planet.pid + "=" + resolveField(planet, field);
  }
  return [line];
}

function dispatch(tokens, operations, registry) {
  const command = tokens[0];
  if (command === "EXIT" || command === "QUIT") {
    return { lines: [], stop: true };
  }
  if (command === "REGISTER") return { lines: [operations.register(tokens)], stop: false };
  if (command === "UPGRADE") return { lines: [operations.upgrade(tokens)], stop: false };
  if (command === "REMOVE") return { lines: [operations.remove(tokens)], stop: false };
  if (command === "ROLLBACK") return { lines: [operations.rollback(tokens)], stop: false };
  if (command === "FILTER" || command === "LEADERBOARD") {
    return { lines: handleSearch(tokens, registry), stop: false };
  }
  if (command === "REPORT") {
    return { lines: tokens.length !== 1 ? ["ERR ARG"] : renderReport(registry),
      stop: false };
  }
  return { lines: ["ERR COMMAND"], stop: false };
}

function run() {
  const registry = createRegistry();
  const journal = createJournal(registry);
  const operations = createOperations(registry, journal);
  const input = fs.readFileSync(0, "utf8");
  const seen = [];
  for (const raw of input.split(/\r?\n/)) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) continue;
    let result;
    try {
      result = dispatch(tokens, operations, registry);
    } catch (error) {
      result = { lines: ["ERR SYNTAX"], stop: false };
    }
    seen.push(...result.lines);
    if (result.stop) break;
  }
  if (seen.length > 0) process.stdout.write(seen.join("\n") + "\n");
}

run();
