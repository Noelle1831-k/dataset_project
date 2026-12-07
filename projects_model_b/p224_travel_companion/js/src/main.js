"use strict";

const fs = require("fs");
const { LexError, splitLine, takeInt, takeWord, takeEnum } = require("./lexer");
const { MAX_BPS, STATUSES } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { filterTrips, leaderboard } = require("./search");
const { computeReport, renderReport, renderTrip, renderRank, renderInspect } = require("./metrics");

function errorCode(err) {
  return err && err.code ? err.code : "SYNTAX";
}

function hasKey(fields, key) {
  return Object.prototype.hasOwnProperty.call(fields, key);
}

function createRouter() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);

  function doRegister(fields) {
    const tripId = takeInt(fields, "id");
    const name = takeWord(fields, "name");
    const route = takeWord(fields, "route");
    const dist = takeInt(fields, "dist");
    const mins = takeInt(fields, "mins");
    const budget = takeInt(fields, "budget");
    const result = engine.register(tripId, name, route, dist, mins, budget);
    if (result.err !== null) {
      return ["ERR " + result.err];
    }
    return ["OK REGISTER id=" + result.trip.tripId + " score=" + result.trip.score];
  }

  function doUpdate(fields) {
    const tripId = takeInt(fields, "id");
    const patch = {};
    const numericKeys = ["dist", "mins", "budget"];
    for (let i = 0; i < numericKeys.length; i += 1) {
      const key = numericKeys[i];
      if (hasKey(fields, key)) {
        patch[key] = takeInt(fields, key);
      }
    }
    if (hasKey(fields, "route")) {
      patch.route = takeWord(fields, "route");
    }
    if (hasKey(fields, "status")) {
      patch.status = takeEnum(fields, "status", STATUSES);
    }
    const result = engine.update(tripId, patch);
    if (result.err !== null) {
      return ["ERR " + result.err];
    }
    return ["OK UPDATE id=" + result.trip.tripId + " status=" + result.trip.status +
      " score=" + result.trip.score];
  }

  function doRemove(fields) {
    const tripId = takeInt(fields, "id");
    const result = engine.remove(tripId);
    if (result.err !== null) {
      return ["ERR " + result.err];
    }
    return ["OK REMOVE id=" + result.trip.tripId];
  }

  function doRollback(fields) {
    const steps = takeInt(fields, "steps", 1);
    if (steps < 0) {
      return ["ERR BAD_STEPS"];
    }
    const result = engine.rollback(steps);
    return ["ROLLBACK ok=" + result.applied + " depth=" + result.depth];
  }

  function doFilter(fields) {
    const route = hasKey(fields, "route") ? takeWord(fields, "route") : null;
    const low = hasKey(fields, "min") ? takeInt(fields, "min") : null;
    const high = hasKey(fields, "max") ? takeInt(fields, "max") : null;
    const status = hasKey(fields, "status") ? takeEnum(fields, "status", STATUSES) : null;
    const order = takeEnum(fields, "order", ["ASC", "DESC"], "ASC");
    const bounds = [low, high];
    for (let i = 0; i < bounds.length; i += 1) {
      if (bounds[i] !== null && (bounds[i] < 0 || bounds[i] > MAX_BPS)) {
        return ["ERR BAD_RANGE"];
      }
    }
    if (low !== null && high !== null && low > high) {
      return ["ERR BAD_RANGE"];
    }
    const found = filterTrips(registry, route, low, high, status, order === "DESC");
    const lines = ["FILTER count=" + found.length];
    for (let i = 0; i < found.length; i += 1) {
      lines.push(renderTrip(found[i]));
    }
    return lines;
  }

  function doLeaderboard(fields) {
    const k = takeInt(fields, "k", 5);
    if (k < 0) {
      return ["ERR BAD_K"];
    }
    const route = hasKey(fields, "route") ? takeWord(fields, "route") : null;
    const status = hasKey(fields, "status") ? takeEnum(fields, "status", STATUSES) : null;
    const ranked = leaderboard(registry, k, route, status);
    const lines = ["LEADERBOARD count=" + ranked.length];
    for (let i = 0; i < ranked.length; i += 1) {
      lines.push(renderRank(i + 1, ranked[i]));
    }
    return lines;
  }

  function doReport() {
    return [renderReport(computeReport(registry))];
  }

  function doInspect(fields) {
    const tripId = takeInt(fields, "id");
    const trip = registry.get(tripId);
    if (trip === null) {
      return ["ERR NOT_FOUND"];
    }
    return [renderInspect(trip, journal.depth())];
  }

  const handlers = {
    register: doRegister,
    update: doUpdate,
    remove: doRemove,
    rollback: doRollback,
    filter: doFilter,
    leaderboard: doLeaderboard,
    report: doReport,
    inspect: doInspect,
  };

  function handle(verb, fields) {
    if (verb === "EXIT" || verb === "QUIT") {
      return { lines: [], stop: true };
    }
    const handler = handlers[verb.toLowerCase()];
    if (handler === undefined) {
      return { lines: ["ERR UNKNOWN_CMD"], stop: false };
    }
    try {
      return { lines: handler(fields), stop: false };
    } catch (err) {
      return { lines: ["ERR " + errorCode(err)], stop: false };
    }
  }

  return { registry, journal, engine, handle };
}

function run(text) {
  const router = createRouter();
  const rows = text.split("\n");
  const out = [];
  for (let i = 0; i < rows.length; i += 1) {
    let parsed = null;
    try {
      parsed = splitLine(rows[i]);
    } catch (err) {
      out.push("ERR " + errorCode(err));
      continue;
    }
    if (parsed === null) {
      continue;
    }
    const result = router.handle(parsed.verb, parsed.fields);
    for (let j = 0; j < result.lines.length; j += 1) {
      out.push(result.lines[j]);
    }
    if (result.stop) {
      break;
    }
  }
  if (out.length === 0) {
    return "";
  }
  return out.join("\n") + "\n";
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const output = run(input);
  process.stdout.write(output);
  process.exitCode = 0;
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { createRouter, run, errorCode, hasKey, LexError };
