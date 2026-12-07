"use strict";

const fs = require("fs");
const { decodeCommand } = require("./lexer");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { createRegistry } = require("./registry");

const ROUTES = {
  REGISTER: "handleRegister",
  FEED: "handleFeed",
  ENHANCE: "handleEnhance",
  METRICS: "handleMetrics",
  FILTER: "handleFilter",
  ROLLBACK: "handleRollback",
  INSPECT: "handleInspect",
};

function emit(lines) {
  for (const line of lines) {
    console.log(line);
  }
}

function run(text) {
  const engine = createEngine(createRegistry(), createJournal());
  for (const raw of text.split(/\r?\n/)) {
    const line = raw.trim();
    if (!line) {
      continue;
    }
    const decoded = decodeCommand(line);
    if (decoded.error) {
      console.log(`ERR ${decoded.error}`);
      continue;
    }
    if (decoded.command === "EXIT") {
      return 0;
    }
    const handlerName = ROUTES[decoded.command];
    if (!handlerName) {
      console.log("ERR UNKNOWN_CMD");
      continue;
    }
    const result = engine[handlerName](decoded.args);
    emit(result.lines);
    if (result.stop) {
      return 0;
    }
  }
  return 0;
}

process.exitCode = run(fs.readFileSync(0, "utf8"));
