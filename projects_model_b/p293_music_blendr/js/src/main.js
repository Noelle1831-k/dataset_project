"use strict";

const fs = require("fs");
const { parseLine } = require("./lexer");
const { createEngine } = require("./ops");

function buildRoutes(engine) {
  return {
    LOAD: engine.load,
    UPDATE: engine.update,
    REMOVE: engine.remove,
    BLEND: engine.blend,
    ROLLBACK: engine.rollback,
    INSPECT: engine.inspect,
    LEADERBOARD: engine.leaderboard,
  };
}

function run() {
  const engine = createEngine();
  const routes = buildRoutes(engine);
  const lines = fs.readFileSync(0, "utf8").split(/\r?\n/);
  const output = [];
  for (const raw of lines) {
    const parsed = parseLine(raw);
    if (parsed.error !== null) {
      output.push(`ERR ${parsed.error}`);
      continue;
    }
    if (parsed.command === "STOP") break;
    if (parsed.command === null) continue;
    output.push(...routes[parsed.command](parsed.args));
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
  return 0;
}

if (require.main === module) process.exitCode = run();

module.exports = { buildRoutes, run };
