"use strict";

const fs = require("fs");
const domain = require("./domain");
const lexer = require("./lexer");
const registryModule = require("./registry");
const journalModule = require("./journal");
const opsModule = require("./ops");
const searchModule = require("./search");
const metrics = require("./metrics");

function dispatch(command, args, context) {
  switch (command) {
    case "REGISTER":
      return { lines: [context.operations.register(args)], stop: false };
    case "UPDATE":
      return { lines: [context.operations.update(args)], stop: false };
    case "REMOVE":
      return { lines: [context.operations.remove(args)], stop: false };
    case "ROLLBACK":
      return { lines: [context.operations.rollback(args)], stop: false };
    case "FILTER":
      return { lines: context.search.filter(args), stop: false };
    case "COMPARE":
      return { lines: context.search.compare(args), stop: false };
    case "REPORT":
      return { lines: metrics.renderReport(context.registry, args), stop: false };
    case "EXIT":
    case "QUIT":
      if (args.length > 0) {
        throw new domain.DomainError(domain.CODES.SYNTAX);
      }
      return { lines: [], stop: true };
    default:
      throw new domain.DomainError(domain.CODES.UNKNOWN);
  }
}

function run(input) {
  const registry = registryModule.createRegistry();
  const journal = journalModule.createJournal();
  const operations = opsModule.createOperations(registry, journal);
  const search = searchModule.createSearch(registry);
  const context = { registry, journal, operations, search };
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    if (raw.trim().length === 0) {
      continue;
    }
    const tokens = lexer.tokenize(raw);
    if (!lexer.tokenBudgetOk(tokens)) {
      console.log(domain.CODES.SYNTAX);
      continue;
    }
    const command = lexer.normalizeCommand(tokens[0]);
    try {
      const result = dispatch(command, tokens.slice(1), context);
      result.lines.forEach((line) => console.log(line));
      if (result.stop) {
        break;
      }
    } catch (error) {
      const code = error && typeof error.code === "string" ? error.code : domain.CODES.ARG;
      console.log(code);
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
