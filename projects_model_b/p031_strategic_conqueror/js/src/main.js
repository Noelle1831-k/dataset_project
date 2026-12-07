"use strict";
// CommonJS entry point: table router plus buffered stdin-to-stdout loop.
const fs = require("fs");
const lexer = require("./lexer");
const domain = require("./domain");
const registryModule = require("./registry");
const journalModule = require("./journal");
const ops = require("./ops");
const search = require("./search");
const metrics = require("./metrics");

function buildHandlers(engine) {
  function handleFilter(fields) {
    const result = search.filterRegions(engine.stateRegistry, fields);
    return result.err !== null ? result.err : search.filterLines(result.rows);
  }
  function handleReport(fields) {
    if (!engine.isReady()) return "ERR NO_INIT";
    return metrics.reportLines(engine.stateRegistry, engine.state);
  }
  return { INIT: engine.init, MARCH: engine.march, RECRUIT: engine.recruit,
    ROLLBACK: engine.rollback, FILTER: handleFilter, REPORT: handleReport };
}

function runLine(line, handlers) {
  const decoded = lexer.decodeLine(line);
  if (decoded.err !== null) return [decoded.err];
  const handler = handlers[decoded.command];
  if (handler === undefined) return ["ERR CMD"];
  const result = handler(decoded.fields);
  if (Array.isArray(result)) return result;
  return [result];
}

function main() {
  const store = registryModule.createRegistry();
  const log = journalModule.createJournal();
  const engine = ops.createEngine(store, log);
  engine.stateRegistry = store;
  const handlers = buildHandlers(engine);
  const raw = fs.readFileSync(0, "utf8");
  for (const line of raw.split(/\r?\n/)) {
    const trimmed = line.trim();
    if (trimmed === "") continue;
    if (lexer.STOP_WORDS.has(trimmed.split(/\s+/)[0].toUpperCase())) break;
    let lines;
    try {
      lines = runLine(trimmed, handlers);
    } catch (error) {
      lines = ["ERR INTERNAL"];
    }
    if (lines.length > 0) process.stdout.write(lines.join("\n") + "\n");
  }
  process.exitCode = 0;
}

if (require.main === module) main();
module.exports = { buildHandlers, runLine, main };
