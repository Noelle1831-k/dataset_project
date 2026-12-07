"use strict";

const fs = require("fs");
const journalModule = require("./journal");
const lexer = require("./lexer");
const opsModule = require("./ops");
const registryModule = require("./registry");
const search = require("./search");
const { ProtocolError } = lexer;

function dispatch(engine, command, pairs) {
  if (command === "REGISTER") {
    return engine.register(pairs);
  }
  if (command === "UPDATE") {
    return engine.update(pairs);
  }
  if (command === "REMOVE") {
    return engine.remove(pairs);
  }
  if (command === "ROLLBACK") {
    return engine.rollback(pairs);
  }
  if (command === "PREDICT") {
    return search.forecast(engine.repository, pairs);
  }
  if (command === "ROUTE") {
    return search.route(engine.repository, pairs);
  }
  if (command === "REPORT") {
    return search.report(engine.repository, pairs);
  }
  throw new ProtocolError("UNKNOWN");
}

function run(text) {
  const repository = registryModule.createRegistry();
  const log = journalModule.createJournal();
  const engine = opsModule.createOperationEngine(repository, log);
  const lines = text.split(/\r?\n/);
  for (const raw of lines) {
    const line = raw.trim();
    if (line === "") {
      continue;
    }
    try {
      const parsed = lexer.tokenize(line);
      if (parsed.command === "EXIT" || parsed.command === "QUIT") {
        if (parsed.tokens.length > 0) {
          throw new ProtocolError("SYNTAX");
        }
        return 0;
      }
      const pairs = lexer.parsePairs(parsed.tokens);
      for (const response of dispatch(engine, parsed.command, pairs)) {
        console.log(response);
      }
    } catch (error) {
      if (error instanceof ProtocolError) {
        console.log("ERR " + error.code);
      } else {
        console.log("ERR STATE");
      }
    }
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return run(input);
}

if (require.main === module) {
  main();
}

module.exports = { dispatch, run, main };
