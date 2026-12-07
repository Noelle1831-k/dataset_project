"use strict";

const fs = require("fs");
const { tokenize, parseInteger, rejectExtra } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { standings } = require("./search");
const { stats } = require("./metrics");

function initCommand(args, registry, journal) {
  if (rejectExtra(args, ["max"])) return ["ERR ARG"];
  const maximum = Object.prototype.hasOwnProperty.call(args, "max")
    ? parseInteger(args.max, 1, 32) : 8;
  if (maximum === null) return ["ERR ARG"];
  registry.reset(maximum);
  journal.clear();
  return ["OK INIT max=" + maximum + " count=0"];
}

function handleLine(line, world) {
  const parsed = tokenize(line);
  if (parsed.error === "BLANK") return { lines: [], stop: false };
  if (parsed.error !== null) return { lines: ["ERR SYNTAX"], stop: false };
  const { command, args } = parsed;
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(args).length > 0) return { lines: ["ERR ARG"], stop: false };
    return { lines: [], stop: true };
  }
  if (command === "INIT") {
    const lines = initCommand(args, world.registry, world.journal);
    if (lines[0].startsWith("OK ")) world.ready = true;
    return { lines, stop: false };
  }
  if (!world.ready) return { lines: ["ERR STATE"], stop: false };
  if (command === "REGISTER") return { lines: world.ops.register(args), stop: false };
  if (command === "TUNE") return { lines: world.ops.tune(args), stop: false };
  if (command === "RUN") return { lines: world.ops.run(args), stop: false };
  if (command === "UNDO") return { lines: world.ops.undo(args), stop: false };
  if (command === "STANDINGS") return { lines: standings(world.registry, args), stop: false };
  if (command === "STATS") return { lines: stats(world.registry, args), stop: false };
  return { lines: ["ERR UNKNOWN"], stop: false };
}

function createWorld() {
  const registry = createRegistry();
  const journal = createJournal();
  return { registry, journal, ops: createOperations(registry, journal), ready: false };
}

function main() {
  const world = createWorld();
  const input = fs.readFileSync(0, "utf8");
  const output = [];
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    const result = handleLine(line, world);
    for (const text of result.lines) output.push(text);
    if (result.stop) break;
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
  return 0;
}

if (require.main === module) main();
module.exports = { createWorld, handleLine, initCommand, main };
