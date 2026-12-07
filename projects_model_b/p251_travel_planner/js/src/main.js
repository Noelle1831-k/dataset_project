"use strict";
// stdin -> stdout command router for the travel planner engine.

const fs = require("fs");
const { LexError, tokenize, decodeKv } = require("./lexer");
const { DomainError } = require("./domain");
const { createEngine, applyCreate, applyUpdate, applyRemove, applyRollback } = require("./ops");
const { applyPlan, applyFilter, applyLeaderboard } = require("./search");
const { applyReport } = require("./metrics");

const STOP_WORDS = ["EXIT", "QUIT", "EOF"];
const ROUTES = {
  ROUTE: applyCreate,
  UPDATE: applyUpdate,
  REMOVE: applyRemove,
  ROLLBACK: applyRollback,
  PLAN: applyPlan,
  FILTER: applyFilter,
  LEADERBOARD: applyLeaderboard,
  REPORT: applyReport,
};

function dispatch(engine, line) {
  const tokens = tokenize(line);
  if (STOP_WORDS.includes(tokens[0])) return null;
  const handler = ROUTES[tokens[0]];
  if (handler === undefined) throw new LexError("SYNTAX");
  return handler(engine, decodeKv(tokens.slice(1)));
}

function run(text, emit) {
  const engine = createEngine();
  const rows = text.split("\n");
  for (const raw of rows) {
    const line = raw.replace(/\r/g, "");
    if (line.trim() === "") continue;
    let lines;
    try {
      lines = dispatch(engine, line);
    } catch (err) {
      if (err instanceof LexError || err instanceof DomainError) {
        emit("ERR " + err.code + "\n");
      } else {
        emit("ERR ARG\n");
      }
      continue;
    }
    if (lines === null) break;
    for (const out of lines) emit(out + "\n");
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  run(text, (chunk) => process.stdout.write(chunk));
  return 0;
}

main();
