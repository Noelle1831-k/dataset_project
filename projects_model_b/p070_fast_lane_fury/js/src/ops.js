"use strict";

const { parseLine, parseUint, hasKeys } = require("./lexer");
const {
  createRacer,
  normalizeCar,
  normalizeId,
  applyRun,
} = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { applyFilter } = require("./search");
const metrics = require("./metrics");

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function reply(lines, stop = false, ok = true) {
    return { ok, lines, stop };
  }

  function error(code) {
    return reply([`ERR ${code}`], false, false);
  }

  function number(params, key, low, high) {
    const value = parseUint(params[key]);
    if (value === undefined || value < low || value > high) return undefined;
    return value;
  }

  function record(event, id) {
    journal.record(event, id, registry);
    registry.bumpRevision();
  }

  function registerCommand(parsed) {
    if (!hasKeys(parsed, ["id", "car", "speed", "grip"])) return error("SYNTAX");
    const id = normalizeId(parsed.params.id);
    const car = normalizeCar(parsed.params.car);
    const speed = number(parsed.params, "speed", 80, 400);
    const grip = number(parsed.params, "grip", 0, 100);
    if (!id || !car || speed === undefined || grip === undefined) return error("BAD_ARG");
    if (registry.get(id)) return error("DUP_ID");
    record("REGISTER", id);
    registry.register(createRacer(id, car, speed, grip));
    return reply([`OK REGISTER id=${id}`]);
  }

  function runCommand(parsed) {
    if (!hasKeys(parsed, ["id", "laps", "boost"])) return error("SYNTAX");
    const id = normalizeId(parsed.params.id);
    const laps = number(parsed.params, "laps", 1, 60);
    const boost = number(parsed.params, "boost", 0, 40);
    if (!id || laps === undefined || boost === undefined) return error("BAD_ARG");
    const racer = registry.get(id);
    if (!racer) return error("NOT_FOUND");
    record("RUN", id);
    const result = applyRun(racer, laps, boost);
    return reply([
      `OK RUN id=${result.id} score=${result.score} lap=${result.lap} ` +
      `points=${result.points} status=${result.status}`,
    ]);
  }

  function retireCommand(parsed) {
    if (!hasKeys(parsed, ["id"])) return error("SYNTAX");
    const id = normalizeId(parsed.params.id);
    if (!id) return error("BAD_ARG");
    if (!registry.get(id)) return error("NOT_FOUND");
    record("RETIRE", id);
    registry.remove(id);
    return reply([`OK RETIRE id=${id}`]);
  }

  function filterCommand(parsed) {
    if (!hasKeys(parsed, [], ["min_speed", "car", "top", "sort"])) return error("SYNTAX");
    let minSpeed = 0;
    if ("min_speed" in parsed.params) {
      minSpeed = number(parsed.params, "min_speed", 0, 400);
      if (minSpeed === undefined) return error("BAD_ARG");
    }
    let car = null;
    if ("car" in parsed.params) {
      car = normalizeCar(parsed.params.car);
      if (!car) return error("BAD_ARG");
    }
    let top = 0;
    if ("top" in parsed.params) {
      top = number(parsed.params, "top", 1, 100);
      if (top === undefined) return error("BAD_ARG");
    }
    const sortKey = parsed.params.sort === undefined ? "points" : parsed.params.sort;
    if (!["points", "speed", "grip", "id", "best"].includes(sortKey)) return error("BAD_ARG");
    const rows = applyFilter(registry.allRacers(), { minSpeed, car, top, sortKey });
    const lines = rows.map((racer) => metrics.renderRow(racer));
    lines.push(`END count=${rows.length}`);
    return reply(lines);
  }

  function reportCommand(parsed) {
    if (!hasKeys(parsed, [])) return error("SYNTAX");
    const summary = metrics.calculate(registry.allRacers());
    return reply(metrics.renderReport(summary, registry.totalRuns(), registry.totalPoints()));
  }

  function rollbackCommand(parsed) {
    if (!hasKeys(parsed, [], ["steps"])) return error("SYNTAX");
    let steps = 1;
    if ("steps" in parsed.params) {
      steps = number(parsed.params, "steps", 1, 100);
      if (steps === undefined) return error("BAD_ARG");
    }
    const state = journal.rollback(steps);
    if (!state) return error("NO_HISTORY");
    registry.restore(state);
    return reply([`OK ROLLBACK steps=${steps} rev=${state.rev}`]);
  }

  function execute(line) {
    const parsed = parseLine(line);
    if (!parsed) return reply([], false, true);
    if (parsed.error) return error("SYNTAX");
    switch (parsed.command) {
      case "EXIT":
      case "QUIT":
        return Object.keys(parsed.params).length === 0 ? reply([], true) : error("SYNTAX");
      case "REGISTER":
        return registerCommand(parsed);
      case "RUN":
        return runCommand(parsed);
      case "RETIRE":
        return retireCommand(parsed);
      case "FILTER":
        return filterCommand(parsed);
      case "REPORT":
        return reportCommand(parsed);
      case "ROLLBACK":
        return rollbackCommand(parsed);
      default:
        return error("UNKNOWN");
    }
  }

  return { execute, registry, journal };
}

module.exports = { createEngine };
