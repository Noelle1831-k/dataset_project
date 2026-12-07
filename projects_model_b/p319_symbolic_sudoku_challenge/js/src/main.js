"use strict";
// stdin-to-stdout CLI dispatcher; no network, timers or external state.
const fs = require("fs");
const { LexError, parseRequest } = require("./lexer");
const { OperationError, createEngine } = require("./ops");

function dispatch(engine, request) {
  const { command, args } = request;
  switch (command) {
    case "INIT": return engine.init(args);
    case "PLACE": return engine.place(args);
    case "REMOVE": return engine.remove(args);
    case "HINT": return engine.hint(args);
    case "UNDO": return engine.undo(args);
    case "CHECK": return engine.check(args);
    case "STATS": return engine.stats(args);
    default: return null;
  }
}

function run(input, output) {
  const engine = createEngine();
  const lines = input.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    if (lines[i].trim().length === 0) continue;
    try {
      const request = parseRequest(lines[i]);
      if (request.command === "QUIT" || request.command === "EXIT") break;
      output(dispatch(engine, request));
    } catch (error) {
      if (error instanceof LexError || error instanceof OperationError) output(error.code);
      else throw error;
    }
  }
  return 0;
}

if (require.main === module) {
  const data = fs.readFileSync(0, "utf8");
  run(data, (line) => process.stdout.write(`${line}\n`));
}

module.exports = { dispatch, run };
