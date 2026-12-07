"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");

function dispatch(engine, tokens) {
  const command = tokens[0];
  if (command === "EXIT" || command === "QUIT") {
    return { lines: [], stop: true };
  }
  const table = {
    REGISTER: engine.register,
    VENDOR: engine.vendor,
    RECOMMEND: engine.recommend,
    BOOK: engine.book,
    FILTER: engine.filter,
    REPORT: engine.report,
    ROLLBACK: engine.rollback,
  };
  const handler = table[command];
  if (handler === undefined) {
    return { lines: ["ERR CMD"], stop: false };
  }
  const result = handler(tokens.slice(1));
  if (result.error !== null) {
    return { lines: [result.error], stop: false };
  }
  return { lines: result.lines, stop: false };
}

function run(input) {
  const engine = createEngine(createRegistry(), createJournal());
  const output = [];
  const rows = input.split(/\r\n|\r|\n/);
  for (const raw of rows) {
    const tokens = lexer.splitTokens(raw);
    if (tokens.length === 0) {
      continue;
    }
    const result = dispatch(engine, tokens);
    output.push(...result.lines);
    if (result.stop) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  run(input);
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, run, main };
