"use strict";

const fs = require("fs");
const { createJournal } = require("./journal");
const { splitPairs, tokenize } = require("./lexer");
const { formatError, summarise } = require("./metrics");
const { createEngine } = require("./ops");
const { createRegistry } = require("./registry");
const search = require("./search");

const MUTATORS = {
  CREATE: "create",
  SET: "setParam",
  APPLY: "applyPixel",
  INSPECT: "inspect",
  REMOVE: "remove",
  ROLLBACK: "rollback",
};

function handleBare(name, count, registry) {
  // Route argument-less commands (STATS and the exit verbs).
  if (count > 0) {
    return { lines: [], err: "BAD_KEY", stop: false };
  }
  if (name === "STATS") {
    const stats = summarise(registry);
    return { lines: stats.lines, err: stats.err, stop: false };
  }
  return { lines: [], err: null, stop: true };
}

function route(name, rest, engine, registry) {
  // Resolve one command verb into output lines, error code and stop flag.
  if (name === "EXIT" || name === "QUIT" || name === "STATS") {
    return handleBare(name, rest.length, registry);
  }
  const parsed = splitPairs(rest);
  if (parsed.err !== null) {
    return { lines: [], err: parsed.err, stop: false };
  }
  const fields = Object.fromEntries(parsed.pairs);
  if (name === "FILTER") {
    return { ...search.select(registry, fields), stop: false };
  }
  if (name === "RANK") {
    return { ...search.rank(registry, fields), stop: false };
  }
  const method = MUTATORS[name];
  if (method === undefined) {
    return { lines: [], err: "UNKNOWN_CMD", stop: false };
  }
  return { ...engine[method](fields), stop: false };
}

function runText(text) {
  // Execute the whole stdin buffer, one command per line.
  const registry = createRegistry();
  const engine = createEngine(registry, createJournal());
  const output = [];
  for (const raw of text.split("\n")) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    const name = tokens[0].toUpperCase();
    const result = route(name, tokens.slice(1), engine, registry);
    if (result.err !== null) {
      output.push(formatError(result.err));
    } else {
      for (const line of result.lines) {
        output.push(line);
      }
    }
    if (result.stop) {
      break;
    }
  }
  return output;
}

function main() {
  // stdin -> stdout CLI loop with status 0 on every path.
  const text = fs.readFileSync(0, "utf8");
  const lines = runText(text);
  if (lines.length > 0) {
    process.stdout.write(`${lines.join("\n")}\n`);
  }
  return 0;
}

main();

module.exports = { route, runText, handleBare };
