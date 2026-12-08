"use strict";
// Table router and stdin-to-stdout protocol loop.
const fs = require("fs");
const { parseLine, requireKeys, reject } = require("./lexer");
const { renderReport } = require("./metrics");
const { createEngine } = require("./ops");
const { renderFilter } = require("./search");

function dispatch(engine, line) {
  const parsed = parseLine(line);
  if (parsed === null) return { lines: [], stop: false };
  const { command, fields } = parsed;
  if (command === "EXIT" || command === "QUIT") {
    requireKeys(fields, []);
    return { lines: ["OK BYE"], stop: true };
  }
  if (command === "REGISTER") return engine.register(fields);
  if (command === "UPDATE") return engine.update(fields);
  if (command === "REMOVE") return engine.remove(fields);
  if (command === "ROLLBACK") return engine.rollback(fields);
  if (command === "FILTER") return renderFilter(engine.registry, fields);
  if (command === "REPORT") return renderReport(engine.registry, fields);
  reject("UNKNOWN_CMD");
}

function processLine(engine, line) {
  try {
    return dispatch(engine, line);
  } catch (error) {
    const code = error.code === undefined ? "BAD_ARG" : error.code;
    return { lines: [`ERR ${code}`], stop: false };
  }
}

function run() {
  const input = fs.readFileSync(0, "utf8");
  const engine = createEngine();
  const output = [];
  let index = 0;
  const lines = input.split(/\r?\n/);
  while (index < lines.length) {
    const result = processLine(engine, lines[index]);
    for (const line of result.lines) output.push(line);
    index += 1;
    if (result.stop) break;
  }
  if (output.length > 0) process.stdout.write(`${output.join("\n")}\n`);
}

run();
