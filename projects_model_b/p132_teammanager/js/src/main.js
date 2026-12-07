"use strict";

const fs = require("fs");
const { parseLine, ProtocolError } = require("./lexer");
const { createEngine } = require("./ops");
const { buildReport } = require("./metrics");

function route(engine, cmd) {
  if (cmd.name === "EXIT") {
    cmd.only([]);
    return { lines: [], stop: true };
  }
  if (cmd.name === "INIT") {
    return { lines: engine.init(cmd), stop: false };
  }
  if (cmd.name === "SIGN") {
    return { lines: engine.sign(cmd), stop: false };
  }
  if (cmd.name === "TRAIN") {
    return { lines: engine.train(cmd), stop: false };
  }
  if (cmd.name === "MATCH") {
    return { lines: engine.match(cmd), stop: false };
  }
  if (cmd.name === "ROLLBACK") {
    return { lines: engine.rollback(cmd), stop: false };
  }
  if (cmd.name === "REPORT") {
    if (!engine.getState().initialized) {
      throw new ProtocolError("NO_INIT");
    }
    return { lines: buildReport(engine.getState(), cmd), stop: false };
  }
  throw new ProtocolError("UNKNOWN_CMD");
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const output = [];
  const engine = createEngine();
  const lines = input.split("\n");
  for (const raw of lines) {
    if (!raw.trim()) {
      continue;
    }
    try {
      const command = parseLine(raw);
      const result = route(engine, command);
      output.push(...result.lines);
      if (result.stop) {
        break;
      }
    } catch (error) {
      output.push(`ERR ${error.code || "INTERNAL"}`);
    }
  }
  if (output.length > 0) {
    process.stdout.write(`${output.join("\n")}\n`);
  }
  process.exitCode = 0;
}

main();

module.exports = { route, main };
