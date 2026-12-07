"use strict";

const fs = require("fs");
const { CARS, STATUSES, WEATHERS } = require("./domain");
const { ParseError, parseLine, checkKeys, decodeInt, decodeId, decodeEnum } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { OperationError, createOperations } = require("./ops");
const { filterRacers, leaderRows } = require("./search");
const { inspectLine, renderFilter, renderLeaderboard, renderReport } = require("./metrics");

function dispatch(cmd, pairs, registry, journal, ops) {
  if (cmd === "REGISTER") {
    checkKeys(pairs, ["id", "car", "pace", "grip"]);
    const id = decodeId(pairs);
    const car = decodeEnum(pairs, "car", CARS, "BAD_CAR");
    const pace = decodeInt(pairs, "pace", 0, 100);
    const grip = decodeInt(pairs, "grip", 0, 100);
    const racer = ops.register(id, car, pace, grip);
    return { lines: [`OK REGISTER id=${racer.id} status=${racer.status} score=0 best=-1 penalty=0`], stop: false };
  }
  if (cmd === "SPRINT") {
    checkKeys(pairs, ["id", "laps", "traffic", "weather"]);
    const id = decodeId(pairs);
    const laps = decodeInt(pairs, "laps", 1, 8);
    const traffic = decodeInt(pairs, "traffic", 0, 100);
    const weather = decodeEnum(pairs, "weather", WEATHERS, "BAD_WEATHER", false) || "DRY";
    const result = ops.sprint(id, laps, traffic, weather);
    const racer = result.racer;
    return { lines: [`OK SPRINT id=${racer.id} time=${result.time} points=${result.points} `
      + `best=${racer.bestMs} runs=${racer.runs} score=${racer.score} status=${racer.status}`], stop: false };
  }
  if (cmd === "PENALTY") {
    checkKeys(pairs, ["id", "points"]);
    const id = decodeId(pairs);
    const points = decodeInt(pairs, "points", 1, 50);
    const racer = ops.penalty(id, points);
    return { lines: [`OK PENALTY id=${racer.id} penalty=${racer.penalty} status=${racer.status}`], stop: false };
  }
  if (cmd === "UNDO") {
    checkKeys(pairs, []);
    if (journal.undo(registry) === null) throw new OperationError("EMPTY_JOURNAL");
    return { lines: [`OK UNDO remaining=${journal.depth()}`], stop: false };
  }
  if (cmd === "FILTER") {
    checkKeys(pairs, ["status", "car", "min_net"]);
    const status = decodeEnum(pairs, "status", STATUSES, "BAD_STATUS", false);
    const car = decodeEnum(pairs, "car", CARS, "BAD_CAR", false);
    const minNet = decodeInt(pairs, "min_net", -1000000000, 1000000000, false);
    return { lines: renderFilter(filterRacers(registry, { status, car, minNet })), stop: false };
  }
  if (cmd === "LEADERBOARD") {
    checkKeys(pairs, ["metric", "k"]);
    const decoded = decodeEnum(pairs, "metric", ["NET", "BEST", "RUNS"], "BAD_METRIC", false);
    const metric = decoded === null ? "net" : decoded.toLowerCase();
    const limit = decodeInt(pairs, "k", 1, 20, false) || 5;
    return { lines: renderLeaderboard(metric, leaderRows(registry, metric, limit)), stop: false };
  }
  if (cmd === "INSPECT") {
    checkKeys(pairs, ["id"]);
    const id = decodeId(pairs);
    const racer = registry.get(id);
    if (racer === undefined) throw new OperationError("NOT_FOUND");
    return { lines: [inspectLine(racer)], stop: false };
  }
  if (cmd === "REPORT") {
    checkKeys(pairs, []);
    return { lines: [renderReport(registry)], stop: false };
  }
  if (cmd === "EXIT" || cmd === "QUIT") {
    if (Object.keys(pairs).length > 0) throw new ParseError("BAD_ARG");
    return { lines: [], stop: true };
  }
  throw new ParseError("UNKNOWN_COMMAND");
}

function handleLine(line, registry, journal, ops) {
  if (line.trim() === "") return { lines: [], stop: false };
  const parsed = parseLine(line);
  if (parsed.error !== null) return { lines: [`ERR ${parsed.error.code}`], stop: false };
  try {
    return dispatch(parsed.cmd, parsed.pairs, registry, journal, ops);
  } catch (error) {
    if (error instanceof ParseError || error instanceof OperationError) {
      return { lines: [`ERR ${error.code}`], stop: false };
    }
    throw error;
  }
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const ops = createOperations(registry, journal);
  const input = fs.readFileSync(0, "utf8");
  for (const line of input.split("\n")) {
    const result = handleLine(line, registry, journal, ops);
    if (result.lines.length > 0) process.stdout.write(result.lines.join("\n") + "\n");
    if (result.stop) break;
  }
  return 0;
}

main();
