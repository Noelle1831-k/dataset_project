"use strict";

const fs = require("fs");
const {
  LexError, allowOnly, decodeInt, inRange, parseLine, requireKeys,
} = require("./lexer");
const {
  MAX_PLAYERS, MAX_SIDE, MAX_TARGET, MIN_SIDE,
} = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const search = require("./search");
const {
  evaluateMetrics, formatBoardHeader, formatPlayer,
} = require("./metrics");

function createApp() {
  const registry = createRegistry();
  const journal = createJournal();
  const operations = createOperations(registry, journal);

  function handleInit(fields) {
    allowOnly(fields, new Set(["rows", "cols", "players", "target"]));
    requireKeys(fields, ["rows", "cols"]);
    const rows = decodeInt(fields, "rows");
    const cols = decodeInt(fields, "cols");
    const players = decodeInt(fields, "players", 2);
    const target = decodeInt(fields, "target", 0);
    inRange(rows, MIN_SIDE, MAX_SIDE);
    inRange(cols, MIN_SIDE, MAX_SIDE);
    inRange(players, 1, MAX_PLAYERS);
    inRange(target, 0, MAX_TARGET);
    registry.initialize(rows, cols, players, target);
    journal.clear();
    return [`OK INIT rows=${rows} cols=${cols} players=${players} target=${target}`];
  }

  function handlePlace(fields) {
    const result = operations.place(fields);
    const placement = result.placement;
    return [`OK PLACE player=${placement.player} tile=${placement.tile} ` +
      `row=${placement.row} col=${placement.col} points=${placement.points} ` +
      `score=${result.score} turn=${result.turn} filled=${result.filled}`];
  }

  function handleRemove(fields) {
    const result = operations.remove(fields);
    const placement = result.placement;
    return [`OK REMOVE tile=${placement.tile} row=${placement.row} col=${placement.col} ` +
      `points=${placement.points} player=${placement.player} ` +
      `score=${result.score} filled=${result.filled}`];
  }

  function handleRollback(fields) {
    const result = operations.rollback(fields);
    return [`OK ROLLBACK steps=${result.steps} entries=${result.entries}`];
  }

  function handleLeaderboard(fields) {
    registry.ensureReady();
    allowOnly(fields, new Set());
    return search.leaderboardLines(registry);
  }

  function handleInspect(fields) {
    registry.ensureReady();
    allowOnly(fields, new Set(["player", "row", "col"]));
    if (Object.prototype.hasOwnProperty.call(fields, "player")) {
      if (Object.prototype.hasOwnProperty.call(fields, "row") ||
          Object.prototype.hasOwnProperty.call(fields, "col")) {
        throw new LexError("ARG");
      }
      const pid = decodeInt(fields, "player");
      inRange(pid, 1, registry.playerCount);
      const metrics = evaluateMetrics(registry);
      return [formatPlayer(registry, metrics, pid)];
    }
    if (Object.prototype.hasOwnProperty.call(fields, "row") ||
        Object.prototype.hasOwnProperty.call(fields, "col")) {
      requireKeys(fields, ["row", "col"]);
      const row = decodeInt(fields, "row");
      const col = decodeInt(fields, "col");
      inRange(row, 0, registry.rows - 1);
      inRange(col, 0, registry.cols - 1);
      const line = search.renderCell(registry.cell(row, col)) ||
        `CELL row=${row} col=${col} tile=NONE player=0 points=0`;
      return [line];
    }
    const metrics = evaluateMetrics(registry);
    const lines = [formatBoardHeader(registry), metrics.renderMetrics()];
    for (const placement of search.occupiedCells(registry)) {
      lines.push(search.renderCell(placement));
    }
    return lines;
  }

  const routes = {
    INIT: handleInit,
    PLACE: handlePlace,
    REMOVE: handleRemove,
    ROLLBACK: handleRollback,
    LEADERBOARD: handleLeaderboard,
    INSPECT: handleInspect,
  };

  function execute(line) {
    const parsed = parseLine(line);
    if (parsed === null) {
      return false;
    }
    if (parsed.command === "EXIT" || parsed.command === "QUIT") {
      return true;
    }
    const handler = routes[parsed.command];
    if (handler === undefined) {
      throw new LexError("CMD");
    }
    const output = handler(parsed.fields);
    for (const text of output) {
      console.log(text);
    }
    return false;
  }

  return { registry, journal, operations, execute };
}

function run() {
  const app = createApp();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    if (raw.trim().length === 0) {
      continue;
    }
    try {
      if (app.execute(raw)) {
        break;
      }
    } catch (error) {
      const code = error && typeof error.code === "string" ? error.code : "ARG";
      console.log(`ERR ${code}`);
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}

module.exports = { createApp, run };
