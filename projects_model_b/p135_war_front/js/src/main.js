"use strict";

const fs = require("fs");

const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { decodeUint, tokenize } = require("./lexer");
const { applyRegister, applyMobilize, applyEngage } = require("./ops");
const { buildCriteria, filterUnits, topUnits } = require("./search");
const {
  evaluateMetrics, renderStats, renderUnit, renderRank,
} = require("./metrics");

const STOP_TOKENS = ["EXIT", "QUIT"];

function resolveCommand(state, command, args) {
  if (command === "REGISTER") {
    return applyRegister(state.reg, state.journal, args);
  }
  if (command === "MOBILIZE") {
    return applyMobilize(state.reg, state.journal, args);
  }
  if (command === "ENGAGE") {
    return applyEngage(state.reg, state.journal, args);
  }
  if (command === "ROLLBACK") {
    if (args.length > 0) {
      return ["ERR SYNTAX"];
    }
    const depth = state.journal.rollback(state.reg);
    return depth === null ? ["ERR EMPTY_JOURNAL"] : ["OK ROLLBACK " + depth];
  }
  if (command === "FILTER") {
    const criteria = buildCriteria(args);
    const rows = filterUnits(state.reg, criteria);
    return rows.length === 0 ? ["NONE"] : rows.map(renderUnit);
  }
  if (command === "LEADERBOARD") {
    if (args.length !== 1) {
      return ["ERR SYNTAX"];
    }
    const count = decodeUint(args[0], 1, 100);
    const rows = topUnits(state.reg, count);
    return rows.length === 0 ? ["NONE"]
      : rows.map((unit, index) => renderRank(index + 1, unit));
  }
  if (command === "STATS") {
    if (args.length > 0) {
      return ["ERR SYNTAX"];
    }
    return [renderStats(evaluateMetrics(state.reg))];
  }
  return ["ERR UNKNOWN_COMMAND"];
}

function handleLine(state, line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return { ok: true, lines: [], stop: false };
  }
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (STOP_TOKENS.includes(command)) {
    return { ok: true, lines: [], stop: true };
  }
  try {
    return { ok: true, lines: resolveCommand(state, command, args), stop: false };
  } catch (err) {
    return { ok: false, lines: ["ERR " + (err.code || "SYNTAX")], stop: false };
  }
}

function run(text) {
  const state = { reg: createRegistry(), journal: createJournal() };
  const rows = text.split("\n");
  for (const raw of rows) {
    const result = handleLine(state, raw);
    for (const line of result.lines) {
      process.stdout.write(line + "\n");
    }
    if (result.stop) {
      break;
    }
  }
}

function main() {
  run(fs.readFileSync(0, "utf8"));
}

main();
