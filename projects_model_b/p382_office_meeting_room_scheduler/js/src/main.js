"use strict";

const fs = require("fs");
const { DomainError, MAX_FLOOR, MIN_FLOOR, WEEK_MINUTES, ensureWindow } = require("./domain");
const { LexError, parseLine, decodeInt, decodeId, requireKeys } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOps } = require("./ops");
const { availableRooms, leaderboardRows } = require("./search");
const {
  renderError, renderFindRow, renderRank, renderRoom, roomMetrics,
} = require("./metrics");

function handleFind(engine, parsed) {
  // Query branch uses the search predicate after full argument validation.
  requireKeys(parsed, ["start", "duration", "seats"], ["floor"]);
  const start = decodeInt(parsed.args.start);
  const duration = decodeInt(parsed.args.duration);
  const seats = decodeInt(parsed.args.seats);
  ensureWindow(start, duration, seats);
  let floor;
  if (Object.prototype.hasOwnProperty.call(parsed.args, "floor")) {
    floor = decodeInt(parsed.args.floor);
    if (floor < MIN_FLOOR || floor > MAX_FLOOR) {
      throw new DomainError("RANGE");
    }
  }
  const rooms = availableRooms(engine.registry, start, duration, seats, floor);
  return [`OK FIND count=${rooms.length}`].concat(rooms.map(renderFindRow));
}

function handleInspect(engine, parsed) {
  requireKeys(parsed, ["room"]);
  const roomId = decodeId(parsed.args.room, 12);
  return [renderRoom(roomMetrics(engine.registry, roomId))];
}

function handleLeaderboard(engine, parsed) {
  // Ranking defaults to the full week and truncates only after stable sorting.
  requireKeys(parsed, ["k"], ["from", "to"]);
  const limit = decodeInt(parsed.args.k);
  const fromMin = decodeInt(parsed.args.from === undefined ? "0" : parsed.args.from);
  const toMin = decodeInt(parsed.args.to === undefined ? String(WEEK_MINUTES) : parsed.args.to);
  const rows = leaderboardRows(engine.registry, limit, fromMin, toMin);
  const lines = [`OK LEADERBOARD n=${rows.length}`];
  rows.forEach((row, index) => {
    lines.push(renderRank(index + 1, row.roomId, row.minutes, row.utilBp));
  });
  return lines;
}

function dispatch(engine, line) {
  // A single table router keeps control flow visible and easy to audit.
  const parsed = parseLine(line);
  if (parsed === null) {
    return { lines: [], stop: false };
  }
  const command = parsed.command;
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(parsed.args).length > 0) {
      throw new LexError("SYNTAX");
    }
    return { lines: [], stop: true };
  }
  if (command === "ADD_ROOM") {
    return { lines: engine.ops.addRoom(parsed), stop: false };
  }
  if (command === "BOOK") {
    return { lines: engine.ops.book(parsed), stop: false };
  }
  if (command === "CANCEL") {
    return { lines: engine.ops.cancel(parsed), stop: false };
  }
  if (command === "ROLLBACK") {
    return { lines: engine.ops.rollback(parsed), stop: false };
  }
  if (command === "FIND") {
    return { lines: handleFind(engine, parsed), stop: false };
  }
  if (command === "INSPECT") {
    return { lines: handleInspect(engine, parsed), stop: false };
  }
  if (command === "LEADERBOARD") {
    return { lines: handleLeaderboard(engine, parsed), stop: false };
  }
  throw new DomainError("UNKNOWN");
}

function run() {
  // The stdin loop catches protocol failures and always continues with exit 0.
  const registry = createRegistry();
  const journal = createJournal();
  const engine = { registry, journal, ops: createOps(registry, journal) };
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split(/\r?\n/)) {
    let result;
    try {
      result = dispatch(engine, raw);
    } catch (error) {
      if (error instanceof LexError || error instanceof DomainError) {
        console.log(renderError(error.code));
        continue;
      }
      throw error;
    }
    for (const line of result.lines) {
      console.log(line);
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}

if (require.main === module) {
  run();
}

module.exports = { dispatch, run };
