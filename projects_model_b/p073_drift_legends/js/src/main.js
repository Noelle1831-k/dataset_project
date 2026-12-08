"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const domain = require("./domain");
const search = require("./search");
const metrics = require("./metrics");
const { createOperationEngine } = require("./ops");

function dispatch(engine, command, tokens) {
  if (command === "EXIT" || command === "QUIT") {
    return { lines: [], stop: true };
  }
  if (command === "REGISTER") {
    return { lines: engine.register(tokens).lines, stop: false };
  }
  if (command === "UPDATE") {
    return { lines: engine.update(tokens).lines, stop: false };
  }
  if (command === "REMOVE") {
    return { lines: engine.remove(tokens).lines, stop: false };
  }
  if (command === "ROLLBACK") {
    return { lines: engine.rollback(tokens).lines, stop: false };
  }
  if (command === "FILTER") {
    const fields = lexer.parseFields(tokens);
    const error = lexer.requireFields(fields, ["car", "min_score"]);
    if (error !== null) {
      return { lines: ["ERR " + error], stop: false };
    }
    const minimum = lexer.parseInteger(fields.min_score, 0, 1000000);
    if (minimum === null || (fields.car !== "all" && !domain.CAR_NAMES.includes(fields.car))) {
      return { lines: ["ERR BAD_ARG"], stop: false };
    }
    const rows = search.filterRuns(engine.registry.allRuns(), fields.car, minimum);
    return { lines: metrics.renderFilter(rows), stop: false };
  }
  if (command === "LEADERBOARD") {
    const fields = lexer.parseFields(tokens);
    const error = lexer.requireFields(fields, ["top"]);
    if (error !== null) {
      return { lines: ["ERR " + error], stop: false };
    }
    const top = lexer.parseInteger(fields.top, 1, 20);
    if (top === null) {
      return { lines: ["ERR BAD_ARG"], stop: false };
    }
    return { lines: metrics.renderBoard(search.leaderboard(engine.registry.allRuns(), top)), stop: false };
  }
  if (command === "REPORT") {
    const fields = lexer.parseFields(tokens);
    const error = lexer.requireFields(fields, []);
    if (error !== null) {
      return { lines: ["ERR " + error], stop: false };
    }
    return { lines: [metrics.renderReport(metrics.summarize(engine.registry.allRuns()))], stop: false };
  }
  return { lines: ["ERR CMD"], stop: false };
}

function main() {
  const engine = createOperationEngine();
  const source = fs.readFileSync(0, "utf8");
  const lines = source.split("\n");
  for (let index = 0; index < lines.length; index += 1) {
    const line = lines[index].replace(/\r$/, "");
    const parsed = lexer.splitLine(line);
    if (parsed.command === null) {
      continue;
    }
    const result = dispatch(engine, parsed.command, parsed.tokens);
    for (const output of result.lines) {
      console.log(output);
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}

main();
