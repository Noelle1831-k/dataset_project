"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const ops = require("./ops");
const metrics = require("./metrics");
const search = require("./search");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

const MUTATORS = {
  WALL: ops.opWall,
  PLACE: ops.opPlace,
  REMOVE: ops.opRemove,
  ROTATE: ops.opRotate,
  STEP: ops.opStep,
};
const READERS = { QUERY: search.opQuery, RANK: search.opRank };
const STOP_WORDS = ["EXIT", "QUIT", "EOF"];

function dispatch(reg, journal, command, pairs) {
  if (command === "INIT") {
    journal.push(reg.snapshot());
    const res = ops.opInit(reg, pairs);
    if (res.code !== null) {
      journal.pop();
      return { code: res.code, lines: [] };
    }
    journal.clear();
    return { code: null, lines: [res.line] };
  }
  if (MUTATORS[command] !== undefined) {
    journal.push(reg.snapshot());
    const res = MUTATORS[command](reg, pairs);
    if (res.code !== null) {
      journal.pop();
      return { code: res.code, lines: [] };
    }
    return { code: null, lines: [res.line] };
  }
  if (command === "UNDO") {
    const res = ops.opUndo(reg, journal, pairs);
    return { code: res.code, lines: res.code === null ? [res.line] : [] };
  }
  if (command === "STATE") {
    return { code: null, lines: [metrics.stateLine(reg)] };
  }
  if (command === "EVAL") {
    return reg.state.active ? { code: null, lines: [metrics.evalLine(reg)] } : { code: "NO_LEVEL", lines: [] };
  }
  if (command === "STATS") {
    return reg.state.active ? { code: null, lines: [metrics.statsLine(reg)] } : { code: "NO_LEVEL", lines: [] };
  }
  if (READERS[command] !== undefined) {
    return READERS[command](reg, pairs);
  }
  return { code: "UNKNOWN_CMD", lines: [] };
}

function run(text) {
  const reg = createRegistry();
  const journal = createJournal();
  const out = [];
  for (const raw of text.split("\n")) {
    const tokens = lexer.tokenize(raw);
    if (tokens.length === 0 || lexer.isComment(tokens)) {
      continue;
    }
    const parsed = lexer.splitPairs(tokens);
    if (parsed.pairs === null) {
      out.push("ERR BAD_ARG");
      continue;
    }
    if (STOP_WORDS.includes(parsed.command)) {
      break;
    }
    const result = dispatch(reg, journal, parsed.command, parsed.pairs);
    if (result.code !== null) {
      out.push("ERR " + result.code);
    } else {
      for (const line of result.lines) {
        out.push(line);
      }
    }
  }
  return out;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = run(text);
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, run, main };
