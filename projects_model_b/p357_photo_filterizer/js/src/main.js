"use strict";

const fs = require("fs");
const { DomainError, decodeFilter } = require("./domain");
const { createJournal } = require("./journal");
const { ParseError, decodeInt, decodeWord, isBlank, parseLine } = require("./lexer");
const { formatRanking, formatResults, renderReport } = require("./metrics");
const { createEngine, requireKeys } = require("./ops");
const { createRegistry } = require("./registry");
const { leaderboard, orderPhotos, selectPhotos, truncate } = require("./search");

function handleFilter(fields, registry) {
  if (Object.prototype.hasOwnProperty.call(fields, "mode")) {
    requireKeys(fields, ["mode", "top"]);
    const mode = decodeWord(fields.mode);
    if (mode !== "leaderboard") {
      throw new ParseError("ARG", "unsupported mode");
    }
    const top = decodeInt(fields.top, 0, 1000000);
    return { lines: formatRanking(leaderboard(registry.all(), top)), stop: false };
  }
  requireKeys(fields, ["filter"], ["min", "max", "order", "top"]);
  const filterName = decodeFilter(fields.filter);
  if (filterName === "none") {
    throw new ParseError("ARG", "filter=none is not a query filter");
  }
  const minimum = fields.min === undefined ? undefined : decodeInt(fields.min, 0, 100);
  const maximum = fields.max === undefined ? undefined : decodeInt(fields.max, 0, 100);
  if (minimum !== undefined && maximum !== undefined && minimum > maximum) {
    throw new ParseError("RANGE", "min exceeds max");
  }
  const order = fields.order === undefined ? "id" : decodeWord(fields.order);
  if (!["id", "score", "intensity"].includes(order)) {
    throw new ParseError("ARG", "unsupported order");
  }
  let chosen = selectPhotos(registry.all(), filterName, minimum, maximum);
  chosen = orderPhotos(chosen, order);
  if (fields.top !== undefined) {
    chosen = truncate(chosen, decodeInt(fields.top, 0, 1000000));
  }
  return { lines: formatResults(chosen), stop: false };
}

function dispatch(command, fields, registry, engine, journal) {
  if (command === "LOAD") {
    return { lines: [engine.load(fields)], stop: false };
  }
  if (command === "APPLY") {
    return { lines: [engine.apply(fields)], stop: false };
  }
  if (command === "UPDATE") {
    return { lines: [engine.update(fields)], stop: false };
  }
  if (command === "ROLLBACK") {
    return { lines: [engine.rollback(fields)], stop: false };
  }
  if (command === "INSPECT") {
    return { lines: [engine.inspect(fields)], stop: false };
  }
  if (command === "FILTER") {
    return handleFilter(fields, registry);
  }
  if (command === "REPORT") {
    requireKeys(fields, []);
    return { lines: [renderReport(registry, journal)], stop: false };
  }
  if (command === "EXIT" || command === "QUIT") {
    requireKeys(fields, []);
    return { lines: ["OK BYE"], stop: true };
  }
  throw new ParseError("UNKNOWN_CMD", "unknown command");
}

function runStream(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  const lines = text.split(/\r?\n/);
  for (const raw of lines) {
    if (isBlank(raw)) {
      continue;
    }
    try {
      const parsed = parseLine(raw);
      const result = dispatch(parsed.command, parsed.fields, registry, engine, journal);
      for (const line of result.lines) {
        console.log(line);
      }
      if (result.stop) {
        return 0;
      }
    } catch (error) {
      if (error instanceof ParseError || error instanceof DomainError) {
        console.log(`ERR ${error.code}`);
      } else {
        console.log("ERR ARG");
      }
    }
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const code = runStream(text);
  process.exit(code);
}

main();
