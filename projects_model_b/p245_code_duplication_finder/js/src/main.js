"use strict";

const fs = require("fs");
const { tokenize } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");

const STOP_WORDS = new Set(["EXIT", "QUIT"]);

function dispatch(engine, verb, args) {
  if (STOP_WORDS.has(verb)) return { lines: [], stop: true };
  let lines;
  switch (verb) {
    case "REGISTER": lines = engine.handleRegister(args); break;
    case "UPDATE": lines = engine.handleUpdate(args); break;
    case "REMOVE": lines = engine.handleRemove(args); break;
    case "SCAN": lines = engine.handleScan(args); break;
    case "FILTER": lines = engine.handleFilter(args); break;
    case "REPORT": lines = engine.handleReport(args); break;
    case "ROLLBACK": lines = engine.handleRollback(args); break;
    case "METRICS": lines = engine.handleMetrics(args); break;
    default: return { lines: ["ERR SYNTAX"], stop: false };
  }
  return { lines, stop: false };
}

function handleLine(engine, raw) {
  const words = tokenize(raw);
  if (words.length === 0) return { lines: [], stop: false };
  try {
    return dispatch(engine, words[0], words.slice(1));
  } catch (error) {
    if (error.code) return { lines: [error.code], stop: false };
    throw error;
  }
}

function main() {
  const engine = createEngine(createRegistry(), createJournal());
  const source = fs.readFileSync(0, "utf8");
  for (const raw of source.split("\n")) {
    const result = handleLine(engine, raw.replace(/\r$/, ""));
    for (const line of result.lines) console.log(line);
    if (result.stop) break;
  }
}

main();
