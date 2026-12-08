"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const metrics = require("./metrics");
const ops = require("./ops");
const registryModule = require("./registry");
const search = require("./search");

function inspectRecord(registry, args) {
  lexer.requireKeys(args, ["id"], ["id"]);
  const errorId = lexer.decodeName(args.id, 16);
  const record = registry.get(errorId);
  if (record === undefined) return ["ERR NOT_FOUND"];
  return metrics.formatRecord(record, registry.getTick());
}

function handle(command, args, registry, operations) {
  if (command === "EXIT" || command === "QUIT") {
    lexer.requireKeys(args, []);
    return { lines: [], stop: true };
  }
  if (command === "REGISTER") return { lines: operations.register(args)[1], stop: false };
  if (command === "UPDATE") return { lines: operations.update(args)[1], stop: false };
  if (command === "RESOLVE") return { lines: operations.resolve(args)[1], stop: false };
  if (command === "ROLLBACK") return { lines: operations.rollback(args)[1], stop: false };
  if (command === "FILTER") return { lines: search.filterRecords(registry, args), stop: false };
  if (command === "LEADERBOARD") return { lines: search.leaderboard(registry, args), stop: false };
  if (command === "REPORT") {
    lexer.requireKeys(args, []);
    return { lines: metrics.formatReport(metrics.compute(registry)), stop: false };
  }
  if (command === "INSPECT") return { lines: inspectRecord(registry, args), stop: false };
  return { lines: ["ERR UNKNOWN"], stop: false };
}

function run(text) {
  const registry = registryModule.createRegistry();
  const journal = require("./journal").createJournal();
  const operations = ops.createOperations(registry, journal);
  for (const raw of text.split(/\r\n|\r|\n/)) {
    try {
      const [command, args] = lexer.tokenize(raw);
      if (command === null) continue;
      const result = handle(command, args, registry, operations);
      for (const line of result.lines) console.log(line);
      if (result.stop) break;
    } catch (error) {
      const code = error instanceof lexer.ParseError ? error.code : "ARG";
      console.log(`ERR ${code}`);
    }
  }
  return 0;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  run(data);
}

if (require.main === module) main();

module.exports = { handle, run };
