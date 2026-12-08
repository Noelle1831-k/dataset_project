"use strict";

const fs = require("fs");
const { BLANK, parseLine, requireKeys } = require("./lexer");
const { createEngine } = require("./ops");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");
const { renderState, renderStats } = require("./metrics");
const { renderEnemies, renderTop } = require("./search");

const COMMANDS = ["INIT", "SPAWN", "FIRE", "MOVE", "UPGRADE", "ROLLBACK", "REPORT"];

function route(command, fields, registry, engine) {
  if (command === "INIT") return engine.init(fields);
  if (command === "SPAWN") return engine.spawn(fields);
  if (command === "FIRE") return engine.fire(fields);
  if (command === "MOVE") return engine.move(fields);
  if (command === "UPGRADE") return engine.upgrade(fields);
  if (command === "ROLLBACK") return engine.rollback(fields);
  if (command === "REPORT") {
    if (fields.mode === undefined) return ["ERR ARG"];
    const mode = fields.mode.toLowerCase();
    if (mode === "state") {
      return requireKeys(fields, ["mode"]) ? ["ERR ARG"] : renderState(registry);
    }
    if (mode === "stats") {
      return requireKeys(fields, ["mode"]) ? ["ERR ARG"] : renderStats(registry);
    }
    if (mode === "enemies") return renderEnemies(registry, fields);
    if (mode === "top") return renderTop(registry, fields);
    return ["ERR ARG"];
  }
  return ["ERR COMMAND"];
}

function execute(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  const output = [];
  for (const raw of text.split(/\r?\n/)) {
    const parsed = parseLine(raw);
    if (parsed.command === BLANK) continue;
    if (parsed.error !== null) {
      output.push(`ERR ${parsed.error}`);
      continue;
    }
    if (parsed.command === "EXIT" || parsed.command === "QUIT") {
      if (Object.keys(parsed.fields).length > 0) {
        output.push("ERR ARG");
        continue;
      }
      break;
    }
    if (!COMMANDS.includes(parsed.command)) {
      output.push("ERR COMMAND");
      continue;
    }
    if (!registry.initialized && parsed.command !== "INIT") {
      output.push("ERR STATE");
      continue;
    }
    output.push(...route(parsed.command, parsed.fields, registry, engine));
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const output = execute(text);
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { route, execute, main };
