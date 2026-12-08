"use strict";

const fs = require("fs");
const { ParseFault, parseLine, requireKeys } = require("./lexer");
const { createJournal } = require("./journal");
const { evaluateMetrics } = require("./metrics");
const { OpFault, createOperationEngine } = require("./ops");
const { createRegistry } = require("./registry");
const { filterTasks } = require("./search");

function dispatch(engine, command) {
  const { verb, args } = command;
  let lines;
  if (verb === "INIT") lines = [engine.init(args)];
  else if (verb === "ADD") lines = [engine.add(args)];
  else if (verb === "PROGRESS") lines = [engine.progress(args)];
  else if (verb === "REMOVE") lines = [engine.remove(args)];
  else if (verb === "ROLLBACK") lines = [engine.rollback(args)];
  else if (verb === "FILTER") {
    if (!engine.registry.initialized) throw new OpFault("INIT");
    try {
      lines = filterTasks(engine.registry, args);
    } catch (error) {
      if (error instanceof ParseFault) throw error;
      throw new OpFault("ARG");
    }
  } else if (verb === "REPORT") {
    requireKeys(args, []);
    if (!engine.registry.initialized) throw new OpFault("INIT");
    lines = evaluateMetrics(engine.registry);
  } else if (verb === "EXIT" || verb === "QUIT") {
    requireKeys(args, []);
    return { ok: true, lines: ["BYE"], stop: true };
  } else {
    throw new OpFault("CMD");
  }
  return { ok: true, lines, stop: false };
}

function handleCommand(engine, command) {
  try {
    return dispatch(engine, command);
  } catch (error) {
    const code = error instanceof ParseFault || error instanceof OpFault
      ? error.code : "INTERNAL";
    return { ok: false, lines: [`ERR ${code}`], stop: false };
  }
}

function run(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const output = [];
  const rawLines = text.split("\n");
  for (let index = 0; index < rawLines.length; index += 1) {
    try {
      const command = parseLine(rawLines[index]);
      if (command === null) continue;
      const result = handleCommand(engine, command);
      for (let line = 0; line < result.lines.length; line += 1) {
        output.push(result.lines[line]);
      }
      if (result.stop) break;
    } catch (error) {
      const code = error instanceof ParseFault ? error.code : "SYNTAX";
      output.push(`ERR ${code}`);
    }
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
  return 0;
}

if (require.main === module) {
  const input = fs.readFileSync(0, "utf8");
  process.exitCode = run(input);
}

module.exports = { run };
