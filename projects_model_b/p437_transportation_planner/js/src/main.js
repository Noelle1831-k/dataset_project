"use strict";

const fs = require("fs");
const { tokenize } = require("./lexer");
const {
  createEngine,
  decodeRequest,
  FILTER_SCHEMA,
  RANK_SCHEMA,
  SIMPLE_ID_SCHEMA,
} = require("./ops");
const { applyFilter, applyRank } = require("./search");
const { inspectLines, reportLines } = require("./metrics");

function handle(engine, verb, fields) {
  if (verb === "EXIT" || verb === "QUIT") {
    return { lines: [], stop: true };
  }
  const applied = engine.apply(verb, fields);
  if (applied.handled) {
    return { lines: applied.lines, stop: false };
  }
  if (verb === "FILTER") {
    const parsed = decodeRequest(fields, FILTER_SCHEMA, []);
    return parsed.err ? { lines: ["ERR " + parsed.err], stop: false } : { lines: applyFilter(engine.registry, parsed.values), stop: false };
  }
  if (verb === "RANK") {
    const parsed = decodeRequest(fields, RANK_SCHEMA, []);
    return parsed.err ? { lines: ["ERR " + parsed.err], stop: false } : { lines: applyRank(engine.registry, parsed.values), stop: false };
  }
  if (verb === "INSPECT") {
    const parsed = decodeRequest(fields, SIMPLE_ID_SCHEMA, ["id"]);
    return parsed.err ? { lines: ["ERR " + parsed.err], stop: false } : { lines: inspectLines(engine.registry, parsed.values.id), stop: false };
  }
  if (verb === "REPORT") {
    if (Object.keys(fields).length > 0) {
      return { lines: ["ERR BAD_KEY"], stop: false };
    }
    return { lines: reportLines(engine.registry), stop: false };
  }
  return { lines: ["ERR UNKNOWN_CMD"], stop: false };
}

function run(text) {
  const engine = createEngine();
  const rows = text.split("\n");
  for (const raw of rows) {
    if (raw.trim() === "") {
      continue;
    }
    const request = tokenize(raw);
    if (request.err) {
      console.log("ERR " + request.err);
      continue;
    }
    const result = handle(engine, request.verb, request.fields);
    for (const line of result.lines) {
      console.log(line);
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}

function main() {
  run(fs.readFileSync(0, "utf8"));
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { handle, run, main };
