"use strict";

// Command router and stdin-to-stdout loop for the territory protocol.
const fs = require("fs");
const {
  splitTokens, parseUint, parseKV, parseEnum, normalizeRegion,
} = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { parseFilter, select } = require("./search");
const { renderFilter, leaderboard } = require("./metrics");

function errorLine(code) {
  return { lines: [`ERR ${code}`], stop: false };
}

function handleUpdate(args, engine) {
  if (args.length < 2) {
    return errorLine("SYNTAX");
  }
  const changes = [];
  const seen = new Set();
  for (const token of args.slice(1)) {
    const pair = parseKV(token);
    if (pair === null || seen.has(pair.key)) {
      return errorLine("ARG");
    }
    seen.add(pair.key);
    changes.push(pair);
  }
  const result = engine.update(args[0], changes);
  return result.ok ? { lines: [result.line], stop: false } : errorLine(result.code);
}

function handleLeaderboard(args, registry) {
  if (args.length === 0) {
    return errorLine("SYNTAX");
  }
  const limit = parseUint(args[0]);
  if (limit === null || limit < 1 || limit > 100) {
    return errorLine("ARG");
  }
  let region = null;
  let metric = "score";
  const seen = new Set();
  for (const token of args.slice(1)) {
    const pair = parseKV(token);
    if (pair === null || seen.has(pair.key) || !["region", "metric"].includes(pair.key)) {
      return errorLine("ARG");
    }
    seen.add(pair.key);
    if (pair.key === "region") {
      region = normalizeRegion(pair.value);
      if (region === null) {
        return errorLine("ARG");
      }
    } else {
      metric = parseEnum(pair.value, ["score", "actual", "potential"]);
      if (metric === null) {
        return errorLine("ARG");
      }
    }
  }
  const pool = registry.allTerritories().filter((territory) =>
    territory.status === "active" && (region === null || territory.region === region));
  return { lines: leaderboard(pool, limit, metric), stop: false };
}

function dispatch(line, registry, engine) {
  const parts = splitTokens(line);
  if (parts.length === 0) {
    return { lines: [], stop: false };
  }
  const command = parts[0].toUpperCase();
  const args = parts.slice(1);
  if (command === "EXIT" || command === "QUIT") {
    return { lines: [], stop: true };
  }
  if (command === "REGISTER") {
    if (args.length !== 4) {
      return errorLine("SYNTAX");
    }
    const result = engine.register(...args);
    return result.ok ? { lines: [result.line], stop: false } : errorLine(result.code);
  }
  if (command === "ASSIGN") {
    if (args.length !== 5) {
      return errorLine("SYNTAX");
    }
    const result = engine.assign(...args);
    return result.ok ? { lines: [result.line], stop: false } : errorLine(result.code);
  }
  if (command === "UPDATE") {
    return handleUpdate(args, engine);
  }
  if (command === "REMOVE") {
    if (args.length !== 1) {
      return errorLine("SYNTAX");
    }
    const result = engine.remove(args[0]);
    return result.ok ? { lines: [result.line], stop: false } : errorLine(result.code);
  }
  if (command === "ROLLBACK") {
    if (args.length !== 1) {
      return errorLine("SYNTAX");
    }
    const steps = parseUint(args[0]);
    if (steps === null || steps > 1000) {
      return errorLine("ARG");
    }
    const result = engine.rollback(steps);
    return result.ok ? { lines: [result.line], stop: false } : errorLine(result.code);
  }
  if (command === "FILTER") {
    const spec = parseFilter(args);
    if (spec === null) {
      return errorLine("ARG");
    }
    return { lines: renderFilter(select(registry.allTerritories(), spec)), stop: false };
  }
  if (command === "LEADERBOARD") {
    return handleLeaderboard(args, registry);
  }
  return errorLine("UNKNOWN");
}

function run(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  let buffer = "";
  for (const raw of text.split("\n")) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    let result;
    try {
      result = dispatch(line, registry, engine);
    } catch (error) {
      result = errorLine("ARG");
    }
    if (result.lines.length > 0) {
      buffer += result.lines.join("\n") + "\n";
    }
    if (result.stop) {
      break;
    }
  }
  if (buffer.length > 0) {
    process.stdout.write(buffer);
  }
  return 0;
}

if (require.main === module) {
  run(fs.readFileSync(0, "utf8"));
}

module.exports = { run, dispatch };
