"use strict";
// Command table and stdin-to-stdout loop for the War Command engine.

const fs = require("fs");
const { createWorld } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { parseLine, requireKeys } = require("./lexer");
const { selectUnits, renderFront } = require("./search");
const { renderReport } = require("./metrics");

function createEngine() {
  const world = createWorld();
  const registry = createRegistry();
  const journal = createJournal();
  const operations = createOperations(world, registry, journal);

  function route(parsed) {
    const command = parsed.command;
    if (command === "INIT") {
      return { result: operations.init(parsed), stop: false };
    }
    if (command === "DEPLOY") {
      return { result: operations.deploy(parsed), stop: false };
    }
    if (command === "ORDER") {
      return { result: operations.order(parsed), stop: false };
    }
    if (command === "ROLLBACK") {
      return { result: journal.rollback(parsed, world, registry), stop: false };
    }
    if (command === "FRONT") {
      if (!world.initialized) {
        return { result: { ok: false, lines: ["ERR NO_INIT"] }, stop: false };
      }
      const selection = selectUnits(registry, parsed);
      if (selection.error) {
        return { result: { ok: false, lines: [`ERR ${selection.error}`] }, stop: false };
      }
      return { result: { ok: true, lines: renderFront(selection.units) }, stop: false };
    }
    if (command === "REPORT") {
      if (!world.initialized) {
        return { result: { ok: false, lines: ["ERR NO_INIT"] }, stop: false };
      }
      if (requireKeys(parsed, [])) {
        return { result: { ok: false, lines: ["ERR SYNTAX"] }, stop: false };
      }
      return { result: { ok: true, lines: [renderReport(world, registry)] }, stop: false };
    }
    if (command === "EXIT" || command === "QUIT") {
      return { result: { ok: true, lines: ["BYE"] }, stop: true };
    }
    return { result: { ok: false, lines: ["ERR SYNTAX"] }, stop: false };
  }

  return { route };
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  const engine = createEngine();
  for (let index = 0; index < lines.length; index += 1) {
    const parsed = parseLine(lines[index]);
    if (parsed === null) {
      continue;
    }
    if (parsed.error) {
      console.log(`ERR ${parsed.error}`);
      continue;
    }
    let routed;
    try {
      routed = engine.route(parsed);
    } catch (error) {
      console.log("ERR SYNTAX");
      continue;
    }
    for (const line of routed.result.lines) {
      console.log(line);
    }
    if (routed.stop) {
      break;
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { createEngine, main };
