"use strict";

const { buildLevel, DIRECTIONS, ACTIVE, coordKey } = require("./domain");
const { InputError, requireKeys, parseUint, parseCoord, parseCoordList } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { scoreParts, formatRow } = require("./metrics");
const { filterAndRank } = require("./search");

function createEngine() {
  // Stateful dispatcher shared by every protocol command.
  const registry = createRegistry();
  const journal = createJournal();

  function handleInit(options) {
    requireKeys(options, ["id", "w", "h", "start", "exit"],
      ["id", "w", "h", "start", "exit", "walls", "traps", "stars"]);
    const width = parseUint(options.w, 2, 12, "w");
    const height = parseUint(options.h, 2, 12, "h");
    const start = parseCoord(options.start);
    const exitPos = parseCoord(options.exit);
    const walls = parseCoordList(options.walls === undefined ? "" : options.walls);
    const traps = parseCoordList(options.traps === undefined ? "" : options.traps);
    const stars = parseCoordList(options.stars === undefined ? "" : options.stars);
    const level = buildLevel(options.id, width, height, start, exitPos, walls, traps, stars);
    registry.start(level, true);
    journal.reset();
    const line = `INIT id=${level.levelId} w=${width} h=${height} ` +
      `start=${start[0]}:${start[1]} exit=${exitPos[0]}:${exitPos[1]} ` +
      `stars=${level.stars.size} status=ACTIVE`;
    return { lines: [line], stop: false };
  }

  function handleMove(options) {
    requireKeys(options, ["dir"], ["dir"]);
    const direction = options.dir.toUpperCase();
    if (!Object.prototype.hasOwnProperty.call(DIRECTIONS, direction)) {
      throw new InputError("ARG", "dir");
    }
    const run = registry.current();
    if (run === null) {
      return { lines: ["ERR EMPTY"], stop: false };
    }
    if (run.status !== ACTIVE) {
      return { lines: ["ERR STATE"], stop: false };
    }
    const level = run.level;
    const [dx, dy] = DIRECTIONS[direction];
    let x = run.pos[0];
    let y = run.pos[1];
    const trail = [];
    let terminal = null;
    while (true) {
      const nx = x + dx;
      const ny = y + dy;
      if (nx < 0 || nx >= level.width || ny < 0 || ny >= level.height) {
        break;
      }
      const key = coordKey([nx, ny]);
      if (level.walls.has(key)) {
        break;
      }
      x = nx;
      y = ny;
      trail.push([x, y]);
      if (level.traps.has(key)) {
        terminal = "TRAPPED";
        break;
      }
      if (x === level.exit[0] && y === level.exit[1]) {
        terminal = "CLEARED";
        break;
      }
    }
    if (trail.length === 0) {
      return { lines: ["ERR BLOCKED"], stop: false };
    }
    journal.record(`MOVE ${direction}`, run);
    for (const pos of trail) {
      run.ticks += 1;
      const key = coordKey(pos);
      if (level.stars.has(key)) {
        run.collected.add(key);
      }
    }
    run.pos = [trail[trail.length - 1][0], trail[trail.length - 1][1]];
    run.moves += 1;
    if (terminal !== null) {
      run.status = terminal;
      registry.finalize(run, scoreParts(run).score);
    }
    const line = `MOVE dir=${direction} steps=${trail.length} ticks=${run.ticks} ` +
      `pos=${run.pos[0]}:${run.pos[1]} stars=${run.collected.size}/` +
      `${level.stars.size} status=${run.status}`;
    return { lines: [line], stop: false };
  }

  function handleUndo(options) {
    requireKeys(options, [], ["steps"]);
    const requested = parseUint(options.steps === undefined ? "1" : options.steps, 1, 50, "steps");
    const run = registry.current();
    if (run === null || journal.size() === 0) {
      return { lines: ["ERR EMPTY"], stop: false };
    }
    if (run.finalized) {
      registry.revoke(run.runId);
    }
    const result = journal.undo(run, requested);
    const line = `UNDO requested=${requested} restored=${result.actual} ` +
      `ticks=${run.ticks} status=${run.status}`;
    return { lines: [line], stop: false };
  }

  function handleStatus(options) {
    requireKeys(options, [], []);
    const run = registry.current();
    if (run === null) {
      return { lines: ["ERR EMPTY"], stop: false };
    }
    const parts = scoreParts(run);
    const level = run.level;
    const line = `STATE id=${level.levelId} status=${run.status} ` +
      `pos=${run.pos[0]}:${run.pos[1]} exit=${level.exit[0]}:${level.exit[1]} ` +
      `ticks=${run.ticks} moves=${run.moves} stars=${run.collected.size}/` +
      `${level.stars.size} undo=${journal.size()} score=${parts.score}`;
    return { lines: [line], stop: false };
  }

  function handleScore(options) {
    requireKeys(options, [], []);
    const run = registry.current();
    if (run === null) {
      return { lines: ["ERR EMPTY"], stop: false };
    }
    const parts = scoreParts(run);
    const line = `SCORE id=${run.level.levelId} status=${run.status} score=${parts.score} ` +
      `base=${parts.base} efficiency=${parts.efficiency} ` +
      `completion=${parts.completion} penalty=${parts.penalty}`;
    return { lines: [line], stop: false };
  }

  function handleLeaderboard(options) {
    requireKeys(options, [], ["top", "min", "max"]);
    const top = parseUint(options.top === undefined ? "5" : options.top, 1, 20, "top");
    const minimum = parseUint(options.min === undefined ? "0" : options.min, 0, 1000000, "min");
    const maximum = parseUint(options.max === undefined ? "1000000" : options.max, 0, 1000000, "max");
    if (minimum > maximum) {
      throw new InputError("ARG", "range");
    }
    const rows = filterAndRank(registry.records(), top, minimum, maximum);
    const lines = [`LEADERBOARD results=${rows.length}`];
    rows.forEach((row, index) => lines.push(formatRow(index + 1, row)));
    return { lines, stop: false };
  }

  function handleExit(options) {
    requireKeys(options, [], []);
    return { lines: ["BYE"], stop: true };
  }

  const handlers = {
    INIT: handleInit,
    MOVE: handleMove,
    UNDO: handleUndo,
    STATUS: handleStatus,
    SCORE: handleScore,
    LEADERBOARD: handleLeaderboard,
    EXIT: handleExit,
    QUIT: handleExit,
  };

  function execute(command, options) {
    const handler = handlers[command];
    if (handler === undefined) {
      return { lines: ["ERR COMMAND"], stop: false };
    }
    return handler(options);
  }

  return { registry, journal, execute };
}

module.exports = { createEngine };
