"use strict";

const fs = require("fs");
const { DomainError } = require("./domain");
const { LexError, tokenize } = require("./lexer");
const { createOperations } = require("./ops");

function dispatch(engine, tokens) {
  const body = tokens.slice(1);
  switch (tokens[0]) {
    case "IMPORT": return engine.handleImport(body);
    case "PLACE": return engine.handlePlace(body);
    case "MODIFY": return engine.handleModify(body);
    case "REMOVE": return engine.handleRemove(body);
    case "ROLLBACK": return engine.handleRollback(body);
    case "FILTER": return engine.handleFilter(body);
    case "REPORT": return engine.handleReport(body);
    default: throw new LexError("SYNTAX");
  }
}

function run() {
  const engine = createOperations();
  const input = fs.readFileSync(0, "utf8");
  const output = [];
  for (const raw of input.split(/\r?\n/)) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "EXIT" || tokens[0] === "QUIT") {
      if (tokens.length !== 1) {
        output.push("ERR SYNTAX");
        continue;
      }
      break;
    }
    try {
      output.push(...dispatch(engine, tokens));
    } catch (error) {
      output.push("ERR " + (error instanceof LexError || error instanceof DomainError
        ? error.code : "STATE"));
    }
  }
  process.stdout.write(output.length ? output.join("\n") + "\n" : "");
}

if (require.main === module) {
  run();
}
