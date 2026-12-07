"use strict";

const fs = require("fs");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const {
  tokenize, commandOf, validId, validCategory,
  decodeAmount, decodeSecurity, decodeDay, decodeTopK, decodeLimit,
} = require("./lexer");
const { SORT_KEYS, filterRecords } = require("./search");
const { renderDocument, renderRow, renderReport } = require("./metrics");

function handleInspect(registry, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  if (!validId(args[0])) {
    return ["ERR ARG"];
  }
  const doc = registry.get(args[0]);
  return doc === undefined ? ["ERR NOT_FOUND"] : [renderDocument(doc)];
}

function handleFilter(registry, args) {
  if (args.length !== 6) {
    return ["ERR SYNTAX"];
  }
  const category = args[0];
  if (category !== "*" && !validCategory(category)) {
    return ["ERR ARG"];
  }
  if (!SORT_KEYS.has(args[4])) {
    return ["ERR ARG"];
  }
  const minimum = decodeAmount(args[1]);
  const maximum = decodeAmount(args[2]);
  const security = decodeSecurity(args[3]);
  const limit = decodeLimit(args[5]);
  if (minimum === null || maximum === null || security === null || limit === null) {
    return ["ERR RANGE"];
  }
  if (minimum > maximum) {
    return ["ERR RANGE"];
  }
  const rows = filterRecords(registry.records(), category, minimum, maximum, security, args[4], limit);
  return [`FILTER count=${rows.length}`].concat(rows.map(renderRow));
}

function handleReport(registry, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const day = decodeDay(args[0]);
  const topK = decodeTopK(args[1]);
  if (day === null || topK === null) {
    return ["ERR RANGE"];
  }
  return renderReport(day, registry.records(), topK);
}

function dispatch(engine, registry, tokens) {
  const command = commandOf(tokens);
  const args = tokens.slice(1);
  if (command === "REGISTER") {
    return { lines: engine.register(args), stop: false };
  }
  if (command === "UPDATE") {
    return { lines: engine.update(args), stop: false };
  }
  if (command === "REMOVE") {
    return { lines: engine.remove(args), stop: false };
  }
  if (command === "ROLLBACK") {
    return { lines: engine.rollback(args), stop: false };
  }
  if (command === "INSPECT") {
    return { lines: handleInspect(registry, args), stop: false };
  }
  if (command === "FILTER") {
    return { lines: handleFilter(registry, args), stop: false };
  }
  if (command === "REPORT") {
    return { lines: handleReport(registry, args), stop: false };
  }
  return { lines: ["ERR SYNTAX"], stop: false };
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split(/\r?\n/)) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "EXIT" || tokens[0] === "QUIT") {
      break;
    }
    const result = dispatch(engine, registry, tokens);
    result.lines.forEach((line) => process.stdout.write(`${line}\n`));
    if (result.stop) {
      break;
    }
  }
}

run();
module.exports = { run };
