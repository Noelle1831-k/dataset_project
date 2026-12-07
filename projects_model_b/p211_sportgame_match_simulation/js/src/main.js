"use strict";

const fs = require("fs");
const {
  MAX_SEED, MAX_UNDO, MAX_LIMIT,
  parseLine, parseId, parseStrictInt, isName, requireKeys, onlyKeys,
} = require("./lexer");
const { TYPE_ORD, validVenue, validWeather } = require("./domain");
const { createRegistry, buildMatch } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { leaderboardLines, SORT_KEYS } = require("./search");
const { formatState, formatScore } = require("./metrics");

function createCli() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(journal);

  function handleInit(params) {
    const allowed = ["id", "home", "away", "venue", "weather", "seed"];
    if (!onlyKeys(params, allowed)) {
      return ["ERR SYNTAX"];
    }
    if (!requireKeys(params, allowed)) {
      return ["ERR ARG"];
    }
    const mid = parseId(params.id);
    if (mid === null || !isName(params.home) || !isName(params.away)) {
      return ["ERR ARG"];
    }
    if (!validVenue(params.venue) || !validWeather(params.weather)) {
      return ["ERR ARG"];
    }
    const seed = parseStrictInt(params.seed, -MAX_SEED, MAX_SEED);
    if (seed === null) {
      return ["ERR ARG"];
    }
    if (registry.contains(mid)) {
      return ["ERR DUP"];
    }
    const match = buildMatch({
      id: mid, home: params.home, away: params.away,
      venue: params.venue, weather: params.weather, seed,
    });
    registry.add(match);
    journal.push(mid, {
      tick: 0,
      score: { home: 0, away: 0 },
      stats: { home: Object.assign({}, match.stats.home), away: Object.assign({}, match.stats.away) },
      events: 0,
    });
    return [`OK INIT ${mid} home=${match.home} away=${match.away} ` +
      `venue=${match.venue} weather=${match.weather} seed=${match.seed}`];
  }

  function handleAct(params) {
    const allowed = ["id", "side", "type"];
    if (!onlyKeys(params, allowed)) {
      return ["ERR SYNTAX"];
    }
    if (!requireKeys(params, allowed)) {
      return ["ERR ARG"];
    }
    const mid = parseId(params.id);
    if (mid === null) {
      return ["ERR ARG"];
    }
    const match = registry.get(mid);
    if (match === undefined) {
      return ["ERR NOTFOUND"];
    }
    const side = params.side;
    const kind = params.type;
    if ((side !== "home" && side !== "away") ||
        !Object.prototype.hasOwnProperty.call(TYPE_ORD, kind)) {
      return ["ERR ARG"];
    }
    const result = engine.resolve(match, side, kind);
    return [`OK ACT ${mid} t=${match.tick} side=${side} type=${kind} ` +
      `result=${result} score=${match.score.home}-${match.score.away}`];
  }

  function handleUndo(params) {
    if (!onlyKeys(params, ["id", "count"])) {
      return ["ERR SYNTAX"];
    }
    if (!requireKeys(params, ["id"])) {
      return ["ERR ARG"];
    }
    const mid = parseId(params.id);
    if (mid === null) {
      return ["ERR ARG"];
    }
    const match = registry.get(mid);
    if (match === undefined) {
      return ["ERR NOTFOUND"];
    }
    let count = 1;
    if ("count" in params) {
      count = parseStrictInt(params.count, 1, MAX_UNDO);
      if (count === null) {
        return ["ERR ARG"];
      }
    }
    const applied = engine.undo(match, count);
    if (applied === 0) {
      return ["ERR EMPTY"];
    }
    return [`OK UNDO ${mid} t=${match.tick} undone=${applied} ` +
      `score=${match.score.home}-${match.score.away}`];
  }

  function handleLookup(params, renderer) {
    if (!onlyKeys(params, ["id"])) {
      return ["ERR SYNTAX"];
    }
    if (!requireKeys(params, ["id"])) {
      return ["ERR ARG"];
    }
    const mid = parseId(params.id);
    if (mid === null) {
      return ["ERR ARG"];
    }
    const match = registry.get(mid);
    if (match === undefined) {
      return ["ERR NOTFOUND"];
    }
    return [renderer(match)];
  }

  function handleBoard(params) {
    if (!onlyKeys(params, ["sort", "limit"])) {
      return ["ERR SYNTAX"];
    }
    const sortKey = "sort" in params ? params.sort : "pts";
    if (SORT_KEYS.indexOf(sortKey) < 0) {
      return ["ERR ARG"];
    }
    let limit = 3;
    if ("limit" in params) {
      limit = parseStrictInt(params.limit, 1, MAX_LIMIT);
      if (limit === null) {
        return ["ERR ARG"];
      }
    }
    return leaderboardLines(registry.ordered(), sortKey, limit);
  }

  function dispatch(line) {
    const parsed = parseLine(line);
    if (parsed === null) {
      return { lines: ["ERR SYNTAX"], stop: false };
    }
    const { command, params } = parsed;
    if (command === "EXIT" || command === "QUIT") {
      return { lines: [], stop: true };
    }
    if (command === "INIT") {
      return { lines: handleInit(params), stop: false };
    }
    if (command === "ACT") {
      return { lines: handleAct(params), stop: false };
    }
    if (command === "UNDO") {
      return { lines: handleUndo(params), stop: false };
    }
    if (command === "STATE") {
      return { lines: handleLookup(params, formatState), stop: false };
    }
    if (command === "SCORE") {
      return { lines: handleLookup(params, formatScore), stop: false };
    }
    if (command === "LEADERBOARD") {
      return { lines: handleBoard(params), stop: false };
    }
    return { lines: ["ERR SYNTAX"], stop: false };
  }

  function run() {
    const input = fs.readFileSync(0, "utf8");
    const rows = input.split(/\r?\n/);
    for (let i = 0; i < rows.length; i += 1) {
      const line = rows[i].trim();
      if (line.length === 0) {
        continue;
      }
      let outcome;
      try {
        outcome = dispatch(line);
      } catch (error) {
        outcome = { lines: ["ERR ARG"], stop: false };
      }
      for (let j = 0; j < outcome.lines.length; j += 1) {
        console.log(outcome.lines[j]);
      }
      if (outcome.stop) {
        break;
      }
    }
    return 0;
  }

  return { dispatch, run, registry, journal, engine };
}

function main() {
  return createCli().run();
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { createCli, main };
