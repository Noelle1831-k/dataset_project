"use strict";

const fs = require("fs");
const lex = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");
const { createEngine } = require("./ops");

const STOP_WORDS = ["EXIT", "QUIT"];

function codeOf(error) {
  return error && error.code ? error.code : "SYNTAX";
}

function dispatch(engine, head, tokens) {
  const fields = lex.decodeFields(tokens);
  if (head === "REGISTER") {
    return engine.register(fields);
  }
  if (head === "INVEST") {
    return engine.invest(fields);
  }
  if (head === "PLAN") {
    return engine.plan(fields);
  }
  if (head === "ROLLBACK") {
    return engine.rollback(fields);
  }
  if (head === "FILTER") {
    return metrics.renderFilter(search.applyFilter(engine.registry, fields));
  }
  if (head === "LEADERBOARD") {
    return metrics.renderLeaderboard(search.rankTop(engine.registry, fields));
  }
  if (head === "REPORT") {
    return metrics.renderReport(engine.registry, fields);
  }
  return lex.fail("UNKNOWN_CMD");
}

function run(text) {
  const engine = createEngine();
  for (const raw of text.split(/\r?\n/)) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    let parsed;
    try {
      parsed = lex.splitArgv(line);
    } catch (error) {
      console.log(`ERR ${codeOf(error)}`);
      continue;
    }
    if (STOP_WORDS.includes(parsed.head)) {
      break;
    }
    try {
      const output = dispatch(engine, parsed.head, parsed.tokens);
      for (const outLine of output) {
        console.log(outLine);
      }
    } catch (error) {
      console.log(`ERR ${codeOf(error)}`);
    }
  }
  return 0;
}

run(fs.readFileSync(0, "utf8"));
process.exitCode = 0;
