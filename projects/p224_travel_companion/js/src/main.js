"use strict";

const fs = require("fs");

const parser = require("./parser");
const { Store } = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");
const { ParseError, parseIntStrict, requireArgs } = parser;

function handleAdd(store, args) {
  requireArgs(args, 7);
  const rid = parser.parseId(args[0]);
  const name = parser.parseName(args[1]);
  const mode = parser.parseMode(args[2]);
  const start = parseIntStrict(args[3], 0, parser.START_MAX);
  const end = parseIntStrict(args[4], 0, parser.START_MAX);
  const dist = parseIntStrict(args[5], 1, parser.DIST_MAX);
  const cost = parseIntStrict(args[6], 0, parser.COST_MAX);
  return mutations.addLeg(store, rid, name, mode, start, end, dist, cost);
}

function handleUpdate(store, args) {
  requireArgs(args, 3);
  const rid = parser.parseId(args[0]);
  const field = parser.parseField(args[1]);
  return mutations.updateLeg(store, rid, field, args[2]);
}

function handleGet(store, args) {
  requireArgs(args, 1);
  return query.getRoute(store, parser.parseId(args[0]));
}

function handleList(store, args) {
  requireArgs(args, 2);
  const mode = args[0] === "*" ? null : parser.parseMode(args[0]);
  const cap = parser.parseOptionalInt(args[1], 0, parser.COST_MAX);
  return query.listRoutes(store, mode, cap);
}

function handleRank(store, args) {
  requireArgs(args, 2);
  const k = parseIntStrict(args[0], 1, parser.K_MAX);
  const key = parser.parseKey(args[1]);
  return ranking.rankRoutes(store, k, key);
}

function handlePlan(store, args) {
  requireArgs(args, 2);
  const winStart = parseIntStrict(args[0], 0, parser.START_MAX);
  const winEnd = parseIntStrict(args[1], 0, parser.START_MAX);
  if (winEnd < winStart) {
    throw new ParseError("ARG");
  }
  return ranking.planTrip(store, winStart, winEnd);
}

function dispatch(store, cmd, args) {
  if (cmd === "ADD") {
    return handleAdd(store, args);
  }
  if (cmd === "UPDATE") {
    return handleUpdate(store, args);
  }
  if (cmd === "DEL") {
    requireArgs(args, 1);
    return mutations.deleteLeg(store, parser.parseId(args[0]));
  }
  if (cmd === "UNDO") {
    requireArgs(args, 0);
    return history.undoLast(store);
  }
  if (cmd === "GET") {
    return handleGet(store, args);
  }
  if (cmd === "LIST") {
    return handleList(store, args);
  }
  if (cmd === "RANK") {
    return handleRank(store, args);
  }
  if (cmd === "PLAN") {
    return handlePlan(store, args);
  }
  if (cmd === "STATS") {
    requireArgs(args, 0);
    return analytics.stats(store);
  }
  throw new ParseError("SYNTAX");
}

function run(input) {
  const store = new Store();
  const out = [];
  const rows = input.split("\n");
  for (let i = 0; i < rows.length; i += 1) {
    const line = rows[i].trim();
    if (line.length === 0) {
      continue;
    }
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    const cmd = tokens[0].toUpperCase();
    if (cmd === "QUIT") {
      break;
    }
    let lines = [];
    try {
      lines = dispatch(store, cmd, tokens.slice(1));
    } catch (err) {
      if (err instanceof ParseError) {
        lines = ["ERR " + err.code];
      } else {
        lines = ["ERR ARG"];
      }
    }
    for (const text of lines) {
      out.push(text);
    }
  }
  return out;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = run(input);
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, run, handleAdd, handlePlan };
