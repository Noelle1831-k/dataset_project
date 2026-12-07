"use strict";

const fs = require("fs");
const { decodeId, decodeUInt, onlyKeys, parseFields, tokenize } = require("./lexer");
const { createJournal } = require("./journal");
const { inspectLines, reportLines } = require("./metrics");
const { createEngine } = require("./ops");
const { createRegistry } = require("./registry");
const { filterStudies, leaderboard } = require("./search");

const FILTER_KEYS = ["modality", "region", "status", "minScore", "maxScore"];

function handleRollback(fields, registry, journal) {
  if (!onlyKeys(fields, ["steps"])) return ["ERR SYNTAX"];
  const steps = decodeUInt(fields.steps);
  if (steps === null) return ["ERR ARG"];
  if (steps < 1 || steps > 64) return ["ERR RANGE"];
  const result = journal.rollback(registry, steps);
  if (result.actual === null) return ["ERR EMPTY"];
  return [`OK ROLLBACK steps=${result.actual} depth=${result.remaining}`];
}

function dispatch(command, fields, registry, journal, engine) {
  if (command === "REGISTER") return engine.register(fields);
  if (command === "FIND") return engine.find(fields);
  if (command === "ANALYZE") return engine.analyze(fields);
  if (command === "REMOVE") return engine.remove(fields);
  if (command === "FILTER") {
    if (!onlyKeys(fields, [], FILTER_KEYS)) return ["ERR SYNTAX"];
    return filterStudies(registry, fields);
  }
  if (command === "LEADERBOARD") {
    if (!onlyKeys(fields, ["top"], ["modality", "region"])) return ["ERR SYNTAX"];
    const top = decodeUInt(fields.top);
    if (top === null) return ["ERR ARG"];
    if (top < 1 || top > 20) return ["ERR RANGE"];
    const extra = {};
    for (const key of ["modality", "region"]) {
      if (key in fields) extra[key] = fields[key];
    }
    return leaderboard(registry, top, extra);
  }
  if (command === "ROLLBACK") return handleRollback(fields, registry, journal);
  if (command === "INSPECT" || command === "REPORT") {
    if (!onlyKeys(fields, ["id"])) return ["ERR SYNTAX"];
    const ident = decodeId(fields.id);
    if (ident === null) return ["ERR ARG"];
    const study = registry.get(ident);
    if (study === undefined) return ["ERR NOT_FOUND"];
    if (command === "REPORT" && !study.analyzed) return ["ERR STATE"];
    return command === "REPORT" ? reportLines(study) : inspectLines(study);
  }
  return ["ERR SYNTAX"];
}

function run(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  for (const line of text.split(/\r?\n/)) {
    const tokens = tokenize(line);
    if (tokens.length === 0) continue;
    const command = tokens[0].toUpperCase();
    if (command === "EXIT" || command === "QUIT") {
      if (tokens.length === 1) break;
      console.log("ERR SYNTAX");
      continue;
    }
    const parsed = parseFields(tokens.slice(1));
    const output = parsed.error === null
      ? dispatch(command, parsed.fields, registry, journal, engine)
      : ["ERR SYNTAX"];
    for (const message of output) console.log(message);
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  run(input);
}

if (require.main === module) {
  main();
}

module.exports = { run, dispatch, handleRollback };
