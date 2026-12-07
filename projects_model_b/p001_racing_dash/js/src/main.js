"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const metrics = require("./metrics");
const { createOperationEngine } = require("./ops");
const search = require("./search");

const COMMANDS = new Set(["INIT", "REGISTER", "GRID", "STEP", "ATTACK", "UNDO", "REPORT"]);

function hasUnknown(args, allowed) {
  return Object.keys(args).some((key) => !allowed.has(key));
}

function hasMissing(args, required) {
  return required.some((key) => !Object.prototype.hasOwnProperty.call(args, key));
}

function handleReport(engine, args) {
  const view = Object.prototype.hasOwnProperty.call(args, "view") ? args.view : "state";
  if (view === "state") {
    if (hasUnknown(args, new Set(["view"]))) return "ERR BAD_ARG";
    return metrics.renderState(engine.getRace(), engine.registry, engine.journal.size());
  }
  if (view === "stats") {
    if (hasUnknown(args, new Set(["view"]))) return "ERR BAD_ARG";
    const cars = engine.registry.allCars();
    if (cars.length === 0) return "ERR NO_CARS";
    return metrics.renderStats(cars);
  }
  if (view !== "standings") return "ERR BAD_ARG";
  if (hasUnknown(args, new Set(["view", "status", "min_energy", "sort", "top"]))) {
    return "ERR BAD_ARG";
  }
  let status = null;
  if (Object.prototype.hasOwnProperty.call(args, "status")) {
    status = args.status.toUpperCase();
    if (!search.statusChoices().has(status)) return "ERR BAD_ARG";
  }
  const minEnergy = lexer.parseBounded(args.min_energy || "0", 0, 100);
  const topK = lexer.parseBounded(args.top || "20", 1, 20);
  const sortMode = (args.sort || "total").toLowerCase();
  if (minEnergy === null || topK === null) return "ERR BAD_ARG";
  if (!new Set(["total", "energy", "laps", "name"]).has(sortMode)) return "ERR BAD_ARG";
  const ranked = search.buildLeaderboard(
    engine.registry.allCars(), status, minEnergy, sortMode, topK);
  return metrics.renderStandings(ranked, topK);
}

function dispatch(engine, command, args) {
  if (!COMMANDS.has(command)) return "ERR UNKNOWN_COMMAND";
  if (command === "INIT") {
    if (hasUnknown(args, new Set(["track", "laps"]))) return "ERR BAD_ARG";
    if (hasMissing(args, ["track", "laps"])) return "ERR MISSING_ARG";
    const track = lexer.validName(args.track, 1, 16);
    const laps = lexer.parseBounded(args.laps, 1, 9);
    if (track === null || laps === null) return "ERR BAD_ARG";
    if (engine.getRace().initialized) return "ERR ALREADY_INIT";
    return engine.initRace(track, laps);
  }
  if (command === "REGISTER") {
    if (hasUnknown(args, new Set(["car", "name", "power", "grip"]))) return "ERR BAD_ARG";
    if (hasMissing(args, ["car", "name", "power", "grip"])) return "ERR MISSING_ARG";
    const carId = lexer.validId(args.car);
    const name = lexer.validName(args.name);
    const power = lexer.parseBounded(args.power, 40, 100);
    const grip = lexer.parseBounded(args.grip, 20, 90);
    if (carId === null || name === null || power === null || grip === null) return "ERR BAD_ARG";
    return engine.register(carId, name, power, grip);
  }
  if (command === "GRID") {
    if (hasUnknown(args, new Set(["car", "lane"]))) return "ERR BAD_ARG";
    if (hasMissing(args, ["car", "lane"])) return "ERR MISSING_ARG";
    const carId = lexer.validId(args.car);
    const lane = lexer.parseBounded(args.lane, 1, 4);
    if (carId === null || lane === null) return "ERR BAD_ARG";
    return engine.grid(carId, lane);
  }
  if (command === "STEP") {
    if (hasUnknown(args, new Set(["n"]))) return "ERR BAD_ARG";
    if (hasMissing(args, ["n"])) return "ERR MISSING_ARG";
    const ticks = lexer.parseBounded(args.n, 1, 50);
    if (ticks === null) return "ERR BAD_ARG";
    return engine.step(ticks);
  }
  if (command === "ATTACK") {
    if (hasUnknown(args, new Set(["car", "target"]))) return "ERR BAD_ARG";
    if (hasMissing(args, ["car", "target"])) return "ERR MISSING_ARG";
    const attacker = lexer.validId(args.car);
    const target = lexer.validId(args.target);
    if (attacker === null || target === null) return "ERR BAD_ARG";
    return engine.attack(attacker, target);
  }
  if (command === "UNDO") {
    if (hasUnknown(args, new Set(["n"]))) return "ERR BAD_ARG";
    const steps = lexer.parseBounded(args.n || "1", 1, 20);
    if (steps === null) return "ERR BAD_ARG";
    return engine.undo(steps);
  }
  return handleReport(engine, args);
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const engine = createOperationEngine();
  for (const line of input.split(/\r?\n/)) {
    const parsed = lexer.decodeLine(line);
    if (parsed.command === null) continue;
    if (parsed.error !== null) {
      console.log(`ERR ${parsed.error}`);
      continue;
    }
    if (parsed.command === "EXIT" || parsed.command === "QUIT") break;
    console.log(dispatch(engine, parsed.command, parsed.args));
  }
  return 0;
}

main();
