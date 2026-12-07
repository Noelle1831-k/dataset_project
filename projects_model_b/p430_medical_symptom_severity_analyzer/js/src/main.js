"use strict";
const fs = require("fs");
const { tokenize, commandToken, asciiWord, parseInteger } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { applyFilter, rankLeaderboard } = require("./search");
const { renderReport } = require("./metrics");
function handleFilter(engine, args) {
  if (args.length !== 3) return ["ERR SYNTAX"];
  const symptom = asciiWord(args[0]);
  const low = parseInteger(args[1], 0, 100);
  const high = parseInteger(args[2], 0, 100);
  if (symptom === null || low === null || high === null || low > high) return ["ERR ARG"];
  return applyFilter(engine.registry.records(), symptom, low, high);
}
function handleLeaderboard(engine, args) {
  if (args.length !== 1) return ["ERR SYNTAX"];
  const topK = parseInteger(args[0], 1, 10);
  if (topK === null) return ["ERR ARG"];
  return rankLeaderboard(engine.registry.records(), topK);
}
function handleReport(engine, args) {
  if (args.length !== 1) return ["ERR SYNTAX"];
  if (args[0].toUpperCase() === "ALL") return renderReport("ALL", engine.registry.records());
  const symptom = asciiWord(args[0]);
  if (symptom === null) return ["ERR ARG"];
  return renderReport(symptom, engine.registry.bySymptom(symptom));
}
function route(engine, command, args) {
  if (command === "EXIT" || command === "QUIT") return { lines: [], stop: true };
  if (command === "LOG") return { lines: engine.log(args), stop: false };
  if (command === "UPDATE") return { lines: engine.update(args), stop: false };
  if (command === "REMOVE") return { lines: engine.remove(args), stop: false };
  if (command === "INSPECT") return { lines: engine.inspect(args), stop: false };
  if (command === "ROLLBACK") return { lines: engine.rollback(args), stop: false };
  if (command === "FILTER") return { lines: handleFilter(engine, args), stop: false };
  if (command === "LEADERBOARD") return { lines: handleLeaderboard(engine, args), stop: false };
  if (command === "REPORT") return { lines: handleReport(engine, args), stop: false };
  return { lines: ["ERR SYNTAX"], stop: false };
}
function main() {
  const registry = createRegistry();
  const engine = { ...createOperations(registry, createJournal()), registry };
  const output = [];
  const lines = fs.readFileSync(0, "utf8").split("\n");
  for (const line of lines) {
    const tokens = tokenize(line);
    if (tokens.length === 0) continue;
    const command = commandToken(tokens[0]);
    const result = route(engine, command, tokens.slice(1));
    for (const text of result.lines) output.push(text);
    if (result.stop) break;
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
}
main();
