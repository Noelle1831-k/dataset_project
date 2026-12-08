"use strict";

const fs = require("fs");
const { decodeRequest, decodeInt, validateKeys } = require("./lexer");
const { createEngine } = require("./ops");
const { runQuery } = require("./search");
const { buildReport } = require("./metrics");

function route(engine, command, pairs) {
  // Dispatch one decoded request; return output lines and a stop flag.
  if (command === "EXIT" || command === "QUIT") {
    if (pairs && Object.keys(pairs).length > 0) return { lines: ["ERR SYNTAX"], stop: false };
    return { lines: ["BYE"], stop: true };
  }
  let result;
  if (command === "INIT") result = engine.init(pairs);
  else if (command === "MOVE") result = engine.move(pairs);
  else if (command === "ENGAGE") result = engine.engage(pairs);
  else if (command === "UPGRADE") result = engine.upgrade(pairs);
  else if (command === "ROLLBACK") result = engine.rollback(pairs);
  else if (command === "QUERY") result = runQuery(engine.state, engine.registry, pairs, decodeInt, validateKeys);
  else if (command === "REPORT") {
    const invalid = pairs && Object.keys(pairs).length > 0;
    result = invalid ? { ok: false, code: "SYNTAX", lines: [] } : buildReport(engine.state, engine.registry, engine.journal);
  } else return { lines: ["ERR COMMAND"], stop: false };
  if (!result.ok) return { lines: [`ERR ${result.code}`], stop: false };
  return { lines: result.lines, stop: false };
}

function execute(text) {
  // Consume the entire stdin protocol and return the ordered output lines.
  const engine = createEngine();
  const output = [];
  const rows = text.split("\n");
  for (const raw of rows) {
    const line = raw.trim();
    if (line.length === 0 || line.startsWith("#")) continue;
    const request = decodeRequest(raw);
    if (request === null) continue;
    const handled = route(engine, request.command, request.pairs);
    output.push(...handled.lines);
    if (handled.stop) break;
  }
  return output;
}

function main() {
  // File descriptor zero is the only permitted filesystem read.
  const text = fs.readFileSync(0, "utf8");
  const lines = execute(text);
  if (lines.length > 0) process.stdout.write(`${lines.join("\n")}\n`);
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { route, execute };
