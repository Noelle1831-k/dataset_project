"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const journalModule = require("./journal");
const registryModule = require("./registry");

function failure(code) {
  return { ok: false, lines: ["ERR " + code] };
}

function success(lines) {
  return { ok: true, lines };
}

function readInt(kv, key, fallback, low, high) {
  if (!Object.prototype.hasOwnProperty.call(kv, key)) {
    return fallback;
  }
  return lexer.parseIntStrict(kv[key], low, high);
}

function createEngine() {
  const registry = registryModule.createRegistry();
  const journal = journalModule.createJournal();

  return {
    registry,
    journal,

    handleInit(kv) {
      if (lexer.rejectUnknownKeys(kv, ["level", "rows", "cols"])) {
        return failure("BAD_ARG");
      }
      const level = readInt(kv, "level", domain.DEFAULT_LEVEL,
        domain.LEVEL_MIN, domain.LEVEL_MAX);
      const rows = readInt(kv, "rows", domain.DEFAULT_SIZE,
        domain.SIZE_MIN, domain.SIZE_MAX);
      const cols = readInt(kv, "cols", domain.DEFAULT_SIZE,
        domain.SIZE_MIN, domain.SIZE_MAX);
      if (level === null || rows === null || cols === null) {
        return failure("BAD_ARG");
      }
      if (registry.ready && (registry.steps > 0 || registry.stars > 0)) {
        return failure("BAD_ARG");
      }
      registry.reset(level, rows, cols);
      journal.clear();
      return success([
        `OK INIT level=${level} rows=${rows} cols=${cols} ` +
        `walls=${registry.wallTotal} stars=${registry.starTotal}`,
      ]);
    },

    handleMove(kv) {
      if (lexer.rejectUnknownKeys(kv, ["d"])) {
        return failure("BAD_ARG");
      }
      if (!registry.ready) {
        return failure("NO_INIT");
      }
      if (registry.finished) {
        return failure("FINISHED");
      }
      if (!Object.prototype.hasOwnProperty.call(kv, "d")) {
        return failure("BAD_ARG");
      }
      const direction = kv.d.toUpperCase();
      if (domain.DIRECTIONS[direction] === undefined) {
        return failure("BAD_ARG");
      }
      const target = domain.stepCell(registry.row, registry.col, direction);
      if (!domain.inBounds(registry.rows, registry.cols, target.row, target.col)) {
        return failure("BOUNDS");
      }
      if (registry.isWall(target.row, target.col)) {
        return failure("WALL");
      }
      journal.recordMove(registry.row, registry.col, registry.steps, registry.finished);
      registry.row = target.row;
      registry.col = target.col;
      registry.steps += 1;
      registry.moves += 1;
      const exit = domain.exitCell(registry.rows, registry.cols);
      if (target.row === exit.row && target.col === exit.col) {
        registry.finished = true;
      }
      const star = registry.hasStar(target.row, target.col) ? 1 : 0;
      return success([
        `OK MOVE at=${target.row},${target.col} steps=${registry.steps} star=${star}`,
      ]);
    },

    handleCollect(kv) {
      if (lexer.rejectUnknownKeys(kv, [])) {
        return failure("BAD_ARG");
      }
      if (!registry.ready) {
        return failure("NO_INIT");
      }
      if (registry.finished) {
        return failure("FINISHED");
      }
      if (!registry.hasStar(registry.row, registry.col)) {
        return failure("NO_STAR");
      }
      const distance = domain.manhattan({ row: 0, col: 0 },
        { row: registry.row, col: registry.col });
      journal.recordCollect(registry.row, registry.col, registry.stars, distance);
      registry.takeStar(registry.row, registry.col);
      registry.stars += 1;
      registry.collects += 1;
      registry.collectedDistances.push(distance);
      return success([
        `OK COLLECT stars=${registry.stars} total=${registry.starTotal}`,
      ]);
    },

    handleUndo(kv) {
      if (lexer.rejectUnknownKeys(kv, ["n"])) {
        return failure("BAD_ARG");
      }
      if (!registry.ready) {
        return failure("NO_INIT");
      }
      const count = readInt(kv, "n", null, 1, 2000);
      if (count === null) {
        return failure("BAD_ARG");
      }
      if (count > journal.size()) {
        return failure("UNDO_RANGE");
      }
      for (let i = 0; i < count; i += 1) {
        this.replay(journal.popLast());
      }
      registry.undos += 1;
      return success([`OK UNDO steps=${registry.steps} undone=${count}`]);
    },

    replay(entry) {
      if (entry.kind === journalModule.COLLECT_KIND) {
        registry.stars = entry.stars;
        registry.collects -= 1;
        registry.putStar(entry.row, entry.col);
        if (registry.collectedDistances.length > 0) {
          registry.collectedDistances.pop();
        }
        return;
      }
      registry.row = entry.row;
      registry.col = entry.col;
      registry.steps = entry.steps;
      registry.finished = entry.finished;
      registry.moves -= 1;
    },
  };
}

module.exports = { createEngine, failure, success };
