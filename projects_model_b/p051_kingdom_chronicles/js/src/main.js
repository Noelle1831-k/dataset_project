"use strict";

const fs = require("fs");

const { MAX_TROOPS, parseTerritory, scoreOf } = require("./domain");
const { JournalError, createJournal } = require("./journal");
const {
  LexError,
  decodeAsset,
  decodeHouse,
  decodeId,
  decodeInt,
  isCommandWord,
  pairMap,
  requireKeys,
  splitLine,
  splitPairs,
} = require("./lexer");
const { formatAssets, formatKingdom, globalReport } = require("./metrics");
const { OperationError, createEngine } = require("./ops");
const { createRegistry } = require("./registry");
const { KEY_FIELDS, SearchError, leaderboard } = require("./search");

const MAX_RESOURCE = 1000000;
const MAX_QUERY = 1000000000;

function handleFound(engine, mapping) {
  requireKeys(mapping, ["id", "house", "gold", "grain"], ["id", "house", "gold", "grain"]);
  return engine.found(
    decodeId(mapping.id),
    decodeHouse(mapping.house),
    decodeInt(mapping.gold, 0, MAX_RESOURCE),
    decodeInt(mapping.grain, 0, MAX_RESOURCE),
  );
}

function handleDevelop(engine, mapping) {
  requireKeys(mapping, ["id", "asset"], ["id", "asset"]);
  return engine.develop(decodeId(mapping.id), decodeAsset(mapping.asset));
}

function handleRecruit(engine, mapping) {
  requireKeys(mapping, ["id", "troops"], ["id", "troops"]);
  return engine.recruit(decodeId(mapping.id), decodeInt(mapping.troops, 1, MAX_TROOPS));
}

function handleMarch(engine, mapping) {
  requireKeys(mapping, ["id", "target", "troops"], ["id", "target", "troops"]);
  const kid = decodeId(mapping.id);
  const troops = decodeInt(mapping.troops, 1, MAX_TROOPS);
  let decoded;
  try {
    decoded = parseTerritory(mapping.target);
  } catch (error) {
    throw new LexError("RANGE");
  }
  return engine.march(kid, decoded.index, decoded.territory, troops);
}

function handleRollback(registry, journal, mapping) {
  requireKeys(mapping, ["steps"], ["steps"]);
  const steps = decodeInt(mapping.steps, 1, MAX_RESOURCE);
  const result = journal.rollback(registry, steps);
  return ["OK ROLLBACK restored=" + result.restored + " turn=" + result.turn];
}

function handleRank(registry, mapping) {
  requireKeys(mapping, ["k"], ["k", "by", "min", "max"]);
  const k = decodeInt(mapping.k, 1, 1000);
  const field = (mapping.by === undefined ? "score" : mapping.by).toLowerCase();
  if (!KEY_FIELDS.includes(field)) {
    throw new LexError("RANGE");
  }
  const low = mapping.min === undefined ? 0 : decodeInt(mapping.min, 0, MAX_RESOURCE);
  const high = mapping.max === undefined ? MAX_QUERY : decodeInt(mapping.max, 0, MAX_QUERY);
  if (low > high) {
    throw new LexError("RANGE");
  }
  return leaderboard(registry, field, k, low, high);
}

function handleReport(registry, journal, mapping) {
  requireKeys(mapping, [], ["id"]);
  if (mapping.id !== undefined) {
    const kingdom = registry.get(decodeId(mapping.id));
    if (kingdom === null) {
      throw new OperationError("NOT_FOUND");
    }
    return [formatKingdom(kingdom), formatAssets(kingdom)];
  }
  const scores = registry.all().map((kingdom) => scoreOf(kingdom));
  return globalReport(registry, journal, scores);
}

function dispatch(engine, registry, journal, line) {
  const words = splitLine(line);
  if (words.length === 0) {
    return { lines: [], stop: false };
  }
  if (!isCommandWord(words[0])) {
    throw new LexError("SYNTAX");
  }
  const command = words[0].toUpperCase();
  if (command === "EXIT" || command === "QUIT") {
    if (words.length > 1) {
      throw new LexError("SYNTAX");
    }
    return { lines: [], stop: true };
  }
  const mapping = pairMap(splitPairs(words.slice(1)));
  if (command === "FOUND") {
    return { lines: handleFound(engine, mapping), stop: false };
  }
  if (command === "DEVELOP") {
    return { lines: handleDevelop(engine, mapping), stop: false };
  }
  if (command === "RECRUIT") {
    return { lines: handleRecruit(engine, mapping), stop: false };
  }
  if (command === "MARCH") {
    return { lines: handleMarch(engine, mapping), stop: false };
  }
  if (command === "ROLLBACK") {
    return { lines: handleRollback(registry, journal, mapping), stop: false };
  }
  if (command === "RANK") {
    return { lines: handleRank(registry, mapping), stop: false };
  }
  if (command === "REPORT") {
    return { lines: handleReport(registry, journal, mapping), stop: false };
  }
  throw new LexError("SYNTAX");
}

function run(lines) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  const output = [];
  for (const raw of lines) {
    let result;
    try {
      result = dispatch(engine, registry, journal, raw);
    } catch (error) {
      const code = error instanceof LexError || error instanceof OperationError ||
        error instanceof JournalError || error instanceof SearchError
        ? error.code : "SYNTAX";
      output.push("ERR " + code);
      continue;
    }
    output.push(...result.lines);
    if (result.stop) {
      break;
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = text.split("\n");
  for (const line of run(lines)) {
    process.stdout.write(line + "\n");
  }
  return 0;
}

process.exitCode = main();

module.exports = { run, dispatch, handleRank };
