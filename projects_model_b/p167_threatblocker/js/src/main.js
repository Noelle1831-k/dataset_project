"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const ops = require("./ops");

const STOP_WORDS = ["EXIT", "QUIT"];

function buildTable(engine) {
  return {
    REGISTER: engine.register,
    UPDATE: engine.update,
    CONTAIN: engine.contain,
    FILTER: engine.filter,
    INSPECT: engine.inspect,
    ROLLBACK: engine.rollback,
    REPORT: engine.report,
  };
}

function run(text, write) {
  const engine = ops.createEngine();
  const table = buildTable(engine);
  for (const raw of text.split("\n")) {
    const parsed = lexer.splitLine(raw);
    if (parsed.error) {
      write(parsed.error);
      continue;
    }
    if (!parsed.command) {
      continue;
    }
    if (STOP_WORDS.includes(parsed.command)) {
      if (parsed.fields.length > 0) {
        write("ERR BAD_ARG");
        continue;
      }
      break;
    }
    const handler = table[parsed.command];
    if (handler === undefined) {
      write("ERR UNKNOWN_COMMAND");
      continue;
    }
    const result = handler(parsed.fields);
    for (const line of result.lines) {
      write(line);
    }
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const out = [];
  run(text, (line) => out.push(line));
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}
