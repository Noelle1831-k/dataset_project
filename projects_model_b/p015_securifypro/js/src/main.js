"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const domain = require("./domain");
const metrics = require("./metrics");
const search = require("./search");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");

function fail(error) {
  return { ok: false, lines: [], error };
}

function handleFilter(engine, pairs) {
  const fields = lexer.rejectUnknown(pairs, ["kind", "status", "min_risk", "max_risk"]);
  if (fields !== null) {
    return fail(fields);
  }
  let kind;
  let status;
  let minimum;
  let maximum;
  if (Object.prototype.hasOwnProperty.call(pairs, "kind")) {
    kind = domain.normalizeKind(pairs.kind);
    if (kind === undefined) {
      return fail("VALUE");
    }
  }
  if (Object.prototype.hasOwnProperty.call(pairs, "status")) {
    const decoded = lexer.parseEnum(pairs.status, domain.STATUSES);
    if (decoded.error !== null) {
      return fail(decoded.error);
    }
    status = decoded.value;
  }
  for (const key of ["min_risk", "max_risk"]) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
      continue;
    }
    const decoded = lexer.parseInteger(pairs[key]);
    if (decoded.error !== null) {
      return fail(decoded.error);
    }
    if (decoded.value < 0 || decoded.value > 10000) {
      return fail("RANGE");
    }
    if (key === "min_risk") {
      minimum = decoded.value;
    } else {
      maximum = decoded.value;
    }
  }
  if (minimum !== undefined && maximum !== undefined && minimum > maximum) {
    return fail("RANGE");
  }
  const matches = search.filterAssets(engine.registry, kind, status, minimum, maximum);
  const lines = ["FILTER count=" + matches.length];
  for (const asset of matches) {
    lines.push(metrics.formatAsset(asset));
  }
  return { ok: true, lines, error: null };
}

function handleLeaderboard(engine, pairs) {
  const fields = lexer.rejectUnknown(pairs, ["k"]);
  if (fields !== null) {
    return fail(fields);
  }
  const limit = lexer.parseBounded(pairs, "k", 1, 10, 3);
  if (limit.error !== null) {
    return fail(limit.error);
  }
  if (engine.registry.size() === 0) {
    return fail("EMPTY");
  }
  const ranked = search.leaderboardAssets(engine.registry, limit.value);
  const lines = ["LEADERBOARD k=" + limit.value];
  let rank = 1;
  for (const asset of ranked) {
    lines.push(metrics.formatRank(rank, asset));
    rank += 1;
  }
  return { ok: true, lines, error: null };
}

function handleReport(engine, pairs) {
  const fields = lexer.rejectUnknown(pairs, ["id"]);
  if (fields !== null) {
    return fail(fields);
  }
  if (!Object.prototype.hasOwnProperty.call(pairs, "id")) {
    return { ok: true, lines: [metrics.formatSummary(metrics.summary(engine.registry))], error: null };
  }
  const id = lexer.parseId(pairs.id);
  if (id.error !== null) {
    return fail(id.error);
  }
  const asset = engine.registry.get(id.value);
  if (asset === undefined) {
    return fail("NOTFOUND");
  }
  return { ok: true, lines: [metrics.formatReport(asset)], error: null };
}

function handleRollback(engine, pairs) {
  return engine.rollback(pairs);
}

const ROUTES = {
  REGISTER: (engine, pairs) => engine.register(pairs),
  UPDATE: (engine, pairs) => engine.update(pairs),
  REMOVE: (engine, pairs) => engine.remove(pairs),
  FILTER: handleFilter,
  LEADERBOARD: handleLeaderboard,
  REPORT: handleReport,
  ROLLBACK: handleRollback,
};

function dispatch(command, pairs, engine) {
  const handler = ROUTES[command];
  if (typeof handler !== "function") {
    return fail("CMD");
  }
  return handler(engine, pairs);
}

function run(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = { registry, journal };
  const operations = createOperationEngine(registry, journal);
  engine.register = operations.register;
  engine.update = operations.update;
  engine.remove = operations.remove;
  engine.rollback = operations.rollback;
  const outputs = [];
  const lines = text.split(/\r?\n/);
  for (const raw of lines) {
    const line = raw.trim();
    if (line === "") {
      continue;
    }
    const parsedResult = lexer.tokenize(line);
    if (parsedResult.error !== null) {
      outputs.push("ERR " + parsedResult.error);
      continue;
    }
    const command = parsedResult.parsed.command;
    const pairs = parsedResult.parsed.pairs;
    if (command === "EXIT" || command === "QUIT") {
      if (Object.keys(pairs).length > 0) {
        outputs.push("ERR FIELD");
        continue;
      }
      break;
    }
    let result;
    try {
      result = dispatch(command, pairs, engine);
    } catch (error) {
      result = fail("INTERNAL");
    }
    if (!result.ok) {
      outputs.push("ERR " + result.error);
      continue;
    }
    for (const output of result.lines) {
      outputs.push(output);
    }
  }
  if (outputs.length > 0) {
    process.stdout.write(outputs.join("\n") + "\n");
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  run(text);
}

if (require.main === module) {
  main();
}

module.exports = { run, dispatch, handleFilter, handleLeaderboard, handleReport };
