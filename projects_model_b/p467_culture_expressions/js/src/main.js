"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const ops = require("./ops");
const registry = require("./registry");
const journal = require("./journal");
const search = require("./search");
const metrics = require("./metrics");

function dispatch(command, args, context) {
  if (command === "REGISTER") return { lines: context.engine.register(args), stop: false };
  if (command === "UPDATE") return { lines: context.engine.update(args), stop: false };
  if (command === "REMOVE") return { lines: context.engine.remove(args), stop: false };
  if (command === "ROLLBACK") return { lines: context.engine.rollback(args), stop: false };
  if (command === "FILTER") return { lines: search.filterExpressions(context.store, args), stop: false };
  if (command === "LEADERBOARD") return { lines: search.leaderboard(context.store, args), stop: false };
  if (command === "REPORT") return { lines: metrics.renderReport(context.store, args), stop: false };
  return { lines: ["ERR CMD"], stop: false };
}

function run() {
  const store = registry.createRegistry();
  const context = { store, engine: ops.createOperations(store, journal.createJournal()) };
  const input = fs.readFileSync(0, "utf8").split(/\r?\n/);
  let index = 0;
  while (index < input.length) {
    const raw = input[index++];
    if (raw.trim() === "") continue;
    const parsed = lexer.parseLine(raw);
    if (parsed.code) {
      console.log("ERR " + parsed.code);
      continue;
    }
    if (parsed.command === "EXIT" || parsed.command === "QUIT") {
      if (Object.keys(parsed.args).length > 0) {
        console.log("ERR ARG");
        continue;
      }
      break;
    }
    let result;
    try {
      result = dispatch(parsed.command, parsed.args, context);
    } catch (error) {
      result = { lines: ["ERR STATE"], stop: false };
    }
    for (const line of result.lines) console.log(line);
  }
}

run();
