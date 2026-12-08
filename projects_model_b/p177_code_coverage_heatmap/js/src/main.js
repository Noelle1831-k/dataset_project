"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const domain = require("./domain");
const registry = require("./registry");
const journal = require("./journal");
const ops = require("./ops");
const search = require("./search");
const metrics = require("./metrics");

function handleFilter(args, repository) {
  if (args.length !== 2) return ["ERR SYNTAX"];
  const minimum = lexer.parseUint(args[0], 0, 10000);
  const maximum = lexer.parseUint(args[1], 0, 10000);
  if (minimum === null || maximum === null || minimum > maximum) return ["ERR RANGE"];
  return search.formatFilter(search.filterRecords(repository.allRecords(), minimum, maximum));
}

function handleLeaderboard(args, repository) {
  if (args.length !== 1) return ["ERR SYNTAX"];
  const k = lexer.parseUint(args[0], 1, 1000);
  if (k === null) return ["ERR RANGE"];
  if (repository.count() === 0) return ["ERR EMPTY"];
  return search.formatLeaderboard(search.topK(repository.allRecords(), k));
}

function handleReport(args, repository) {
  if (args.length !== 0) return ["ERR SYNTAX"];
  return [metrics.reportLine(metrics.evaluateMetrics(repository.allRecords()))];
}

function route(tokens, repository, engine) {
  const command = lexer.commandOf(tokens);
  const args = tokens.slice(1);
  if (command === "REGISTER") return { lines: engine.register(args), stop: false };
  if (command === "UPDATE") return { lines: engine.update(args), stop: false };
  if (command === "REMOVE") return { lines: engine.remove(args), stop: false };
  if (command === "ROLLBACK") return { lines: engine.rollback(args), stop: false };
  if (command === "FILTER") return { lines: handleFilter(args, repository), stop: false };
  if (command === "LEADERBOARD") return { lines: handleLeaderboard(args, repository), stop: false };
  if (command === "REPORT") return { lines: handleReport(args, repository), stop: false };
  if (command === "EXIT" || command === "QUIT") {
    return args.length > 0 ? { lines: ["ERR SYNTAX"], stop: false } : { lines: [], stop: true };
  }
  return { lines: ["ERR CMD"], stop: false };
}

function run(input) {
  const repository = registry.createRegistry();
  const history = journal.createJournal();
  const engine = ops.createOperations(repository, history);
  const output = [];
  const lines = input.split(/\r?\n/);
  for (let index = 0; index < lines.length; index += 1) {
    const tokens = lexer.tokenize(lines[index]);
    if (tokens.length === 0) continue;
    const result = route(tokens, repository, engine);
    result.lines.forEach((line) => output.push(line));
    if (result.stop) break;
  }
  return { output, repository, history };
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const result = run(input);
  if (result.output.length > 0) {
    process.stdout.write(result.output.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { route, run, main };
