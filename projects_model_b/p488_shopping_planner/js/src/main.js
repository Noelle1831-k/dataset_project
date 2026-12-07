"use strict";

const fs = require("fs");
const { ProtocolError, lexLine } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");

function createRouter() {
  const registry = createRegistry();
  const journal = createJournal();
  const operations = createOperations(registry, journal);
  const table = {
    ADD: operations.add,
    UPDATE: operations.update,
    REMOVE: operations.remove,
    PLAN: operations.plan,
    FILTER: operations.filter,
    REPORT: operations.report,
    ROLLBACK: operations.rollback,
  };
  return {
    handle(line) {
      const lexed = lexLine(line);
      if (lexed === null) {
        return { lines: [], stop: false };
      }
      if (lexed.command === "EXIT" || lexed.command === "QUIT") {
        if (Object.keys(lexed.pairs).length !== 0) {
          throw new ProtocolError("SYNTAX");
        }
        return { lines: [], stop: true };
      }
      const action = table[lexed.command];
      if (typeof action !== "function") {
        throw new ProtocolError("COMMAND");
      }
      return { lines: action(lexed.pairs), stop: false };
    },
  };
}

function runStream(text) {
  const router = createRouter();
  const output = [];
  const lines = text.split(/\r?\n/);
  for (const raw of lines) {
    let result;
    try {
      result = router.handle(raw);
    } catch (error) {
      if (!(error instanceof ProtocolError)) {
        throw error;
      }
      output.push(`ERR ${error.code}`);
      continue;
    }
    for (const line of result.lines) {
      output.push(line);
    }
    if (result.stop) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(`${output.join("\n")}\n`);
  }
}

if (require.main === module) {
  runStream(fs.readFileSync(0, "utf8"));
}

module.exports = { createRouter, runStream };
