"use strict";

const fs = require("fs");
const { decodeLine } = require("./lexer");
const { evaluateMetrics } = require("./metrics");
const { createOperationEngine } = require("./ops");
const { filterEvents } = require("./search");

function route(engine, command, args) {
  if (command === "ADD") {
    return engine.add(args);
  }
  if (command === "UPDATE") {
    return engine.update(args);
  }
  if (command === "REMOVE") {
    return engine.remove(args);
  }
  if (command === "INSPECT") {
    return engine.inspect(args);
  }
  if (command === "FILTER") {
    return filterEvents(engine.registry.ordered(), args);
  }
  if (command === "REPORT") {
    return Object.keys(args).length === 0
      ? evaluateMetrics(engine.registry.ordered()) : ["ERR ARG"];
  }
  if (command === "ROLLBACK") {
    return engine.rollback(args);
  }
  return ["ERR SYNTAX"];
}

function run() {
  const engine = createOperationEngine();
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split("\n")) {
    const decoded = decodeLine(raw);
    if (decoded.kind === "empty") {
      continue;
    }
    if (decoded.kind === "error") {
      console.log(decoded.code);
      continue;
    }
    if (decoded.command === "EXIT" || decoded.command === "QUIT") {
      if (Object.keys(decoded.args).length !== 0) {
        console.log("ERR SYNTAX");
      } else {
        break;
      }
      continue;
    }
    for (const line of route(engine, decoded.command, decoded.args)) {
      console.log(line);
    }
  }
}

run();
