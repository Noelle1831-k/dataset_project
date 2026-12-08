"use strict";
const fs = require("fs");
const { splitLine } = require("./lexer");
const { createOperationEngine } = require("./ops");
const { filterRoutes, planTrip } = require("./search");
const { buildReport } = require("./metrics");

function dispatch(engine, command, args) {
  if (command === "REGISTER") return [engine.register(args)];
  if (command === "UPDATE") return [engine.update(args)];
  if (command === "REMOVE") return [engine.remove(args)];
  if (command === "ROLLBACK") return [engine.rollback(args)];
  if (command === "FILTER") return filterRoutes(engine.registry, args);
  if (command === "PLAN") return planTrip(engine.registry, args);
  if (command === "REPORT") return args.length === 0 ? [buildReport(engine.registry)] : ["ERR SYNTAX"];
  return ["ERR COMMAND"];
}

function run() {
  const engine = createOperationEngine();
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split("\n")) {
    const tokens = splitLine(raw.replace(/\r$/, ""));
    if (tokens.length === 0) continue;
    const command = tokens[0].toUpperCase();
    if (command === "EXIT" || command === "QUIT") break;
    for (const line of dispatch(engine, command, tokens.slice(1))) {
      console.log(line);
    }
  }
}

run();
