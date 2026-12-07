"use strict";

const fs = require("fs");
const { tokenize } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOps } = require("./ops");
const { runFilter, leaderboard } = require("./search");
const { runReport } = require("./metrics");

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();
  const ops = createOps(registry, journal);
  return { registry, ops };
}

function dispatch(line, engine) {
  const tokens = tokenize(line);
  if (tokens.length === 0) return { lines: [], stop: false };
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "EXIT" || command === "QUIT") return { lines: [], stop: true };
  if (command === "TRACK") return engine.ops.track(args);
  if (command === "UPDATE") return engine.ops.update(args);
  if (command === "REMOVE") return engine.ops.remove(args);
  if (command === "ROLLBACK") return engine.ops.rollback(args);
  if (command === "FILTER") {
    return { ok: true, lines: runFilter(engine.registry.values(), args), stop: false };
  }
  if (command === "LEADERBOARD") {
    return { ok: true, lines: leaderboard(engine.registry.values(), args), stop: false };
  }
  if (command === "REPORT") {
    const lines = args.length > 0 ? ["ERR ARG"] : runReport(engine.registry.values());
    return { ok: true, lines, stop: false };
  }
  return { ok: false, lines: ["ERR SYNTAX"], stop: false };
}

function main() {
  const engine = createEngine();
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split(/\r?\n/)) {
    const line = raw.trim();
    if (line.length === 0) continue;
    let result;
    try {
      result = dispatch(line, engine);
    } catch (error) {
      result = { lines: ["ERR SYNTAX"], stop: false };
    }
    for (const output of result.lines) console.log(output);
    if (result.stop) break;
  }
}

main();
module.exports = { createEngine, dispatch, main };
