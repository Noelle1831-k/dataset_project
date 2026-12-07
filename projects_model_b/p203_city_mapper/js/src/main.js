"use strict";
// Stdin-to-stdout command router and protocol loop.
const fs = require("fs");
const lexer = require("./lexer");
const metrics = require("./metrics");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const search = require("./search");
const { CityError } = require("./domain");

const STATION_KEYS = new Set(["entity", "id", "zone", "hub"]);
const ROUTE_KEYS = new Set(["entity", "id", "from", "to", "mode", "minutes",
  "distance", "fare", "emission", "traffic"]);
const FILTER_KEYS = new Set(["id", "mode", "from", "to", "status", "min_minutes",
  "max_minutes", "min_fare", "max_fare", "sort", "order", "limit"]);
const REPORT_KEYS = new Set([...FILTER_KEYS, "scope"]);

function decodeIntFields(fields, names) {
  for (const name of names) {
    if (Object.hasOwn(fields, name)) fields[name] = lexer.decodeInt(fields, name, false);
  }
  return fields;
}

function handle(command, params, engine) {
  if (command === "EXIT" || command === "QUIT") {
    lexer.ensureKeys(params, new Set());
    return { lines: [], stop: true };
  }
  if (command === "REGISTER") {
    if (params.entity === "station") {
      lexer.ensureKeys(params, STATION_KEYS);
      decodeIntFields(params, ["zone", "hub"]);
    } else if (params.entity === "route") {
      lexer.ensureKeys(params, ROUTE_KEYS);
      decodeIntFields(params, ["minutes", "distance", "fare", "emission", "traffic"]);
    } else {
      throw new CityError("ARG");
    }
    return { lines: engine.register(params), stop: false };
  }
  if (command === "UPDATE") {
    lexer.ensureKeys(params, new Set(["id", "minutes", "traffic", "status", "fare",
      "distance", "emission"]));
    decodeIntFields(params, ["minutes", "traffic", "fare", "distance", "emission"]);
    return { lines: engine.update(params), stop: false };
  }
  if (command === "REMOVE") {
    lexer.ensureKeys(params, new Set(["id"]));
    return { lines: engine.remove(params), stop: false };
  }
  if (command === "PLAN") {
    lexer.ensureKeys(params, new Set(["from", "to", "preference"]));
    return { lines: engine.plan(params), stop: false };
  }
  if (command === "ROLLBACK") {
    lexer.ensureKeys(params, new Set(["steps"]));
    decodeIntFields(params, ["steps"]);
    return { lines: engine.rollback(params), stop: false };
  }
  if (command === "FILTER" || command === "REPORT") {
    lexer.ensureKeys(params, command === "FILTER" ? FILTER_KEYS : REPORT_KEYS);
    if (command === "REPORT" && (params.scope || "network") !== "network") {
      throw new CityError("ARG");
    }
    decodeIntFields(params, ["min_minutes", "max_minutes", "min_fare", "max_fare", "limit"]);
    const query = search.createRouteQuery(params);
    const selected = search.selectRoutes(engine.registry.allRoutes(), query);
    if (command === "FILTER") return { lines: metrics.formatFilter(selected), stop: false };
    const stats = metrics.summarize(engine.registry.allStations().length, selected);
    return { lines: [metrics.formatReport(stats)], stop: false };
  }
  throw new CityError("UNKNOWN_CMD");
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  engine.registry = registry;
  const source = fs.readFileSync(0, "utf8");
  for (const raw of source.split(/\r?\n/)) {
    try {
      const parsed = lexer.parseLine(raw);
      if (parsed === null) continue;
      const outcome = handle(parsed.command, parsed.params, engine);
      for (const line of outcome.lines) console.log(line);
      if (outcome.stop) return 0;
    } catch (error) {
      if (error instanceof CityError) console.log("ERR " + error.code);
      else console.log("ERR ARG");
    }
  }
  return 0;
}

if (require.main === module) process.exit(run());

module.exports = { handle, run };
