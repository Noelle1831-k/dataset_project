"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const { createEngine } = require("./ops");

function dispatch(engine, line) {
  const parsed = lexer.parseLine(line);
  if (parsed.error) {
    return { lines: ["ERR " + parsed.error], stop: false };
  }
  if (parsed.command === "") {
    return { lines: [], stop: false };
  }
  if (parsed.command === "EXIT") {
    return { lines: ["OK BYE"], stop: true };
  }
  try {
    const result = engine.execute(parsed.command, parsed.fields);
    return { lines: result.lines, stop: false };
  } catch (error) {
    return { lines: ["ERR ARG"], stop: false };
  }
}

function run() {
  const input = fs.readFileSync(0, "utf8");
  const engine = createEngine();
  const output = [];
  const rows = input.split(/\r?\n/);
  for (let index = 0; index < rows.length; index += 1) {
    const result = dispatch(engine, rows[index]);
    for (const line of result.lines) {
      output.push(line);
    }
    if (result.stop) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

run();
