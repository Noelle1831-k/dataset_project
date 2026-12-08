"use strict";

const {
  COLOR_COUNT,
  MAX_SIZE,
  MIN_SIZE,
  applyGravity,
  buildBoard,
  clearMatches,
  matchMask,
} = require("./domain");

function createOperations(registry, journal) {
  function validCoordinates(x1, y1, x2, y2) {
    const board = registry.board;
    if (x1 < 0 || y1 < 0 || x2 < 0 || y2 < 0) {
      return false;
    }
    if (x1 >= board.width || x2 >= board.width) {
      return false;
    }
    return y1 < board.height && y2 < board.height;
  }

  function start(args) {
    if (args.length < 4) {
      return { ok: false, payload: "SYNTAX" };
    }
    const width = args[0];
    const height = args[1];
    const moves = args[2];
    const target = args[3];
    if (width < MIN_SIZE || width > MAX_SIZE || height < MIN_SIZE || height > MAX_SIZE) {
      return { ok: false, payload: "BAD_ARG" };
    }
    if (moves < 1 || moves > 500 || target < 3 || target > 1000) {
      return { ok: false, payload: "BAD_ARG" };
    }
    const expected = width * height;
    if (args.length !== expected + 4) {
      return { ok: false, payload: "SYNTAX" };
    }
    const built = buildBoard(width, height, args.slice(4));
    if (built.error !== null) {
      return { ok: false, payload: built.error };
    }
    registry.start(built.board, moves, target);
    journal.clear();
    return { ok: true, payload: { w: width, h: height, moves, target } };
  }

  function swap(x1, y1, x2, y2) {
    if (!registry.hasGame()) {
      return { ok: false, payload: "NO_GAME" };
    }
    if (!registry.active) {
      return { ok: false, payload: "GAME_OVER" };
    }
    registry.attempts += 1;
    if (!validCoordinates(x1, y1, x2, y2)) {
      registry.invalid += 1;
      return { ok: false, payload: "BAD_ARG" };
    }
    if (Math.abs(x1 - x2) + Math.abs(y1 - y2) !== 1) {
      registry.invalid += 1;
      return { ok: false, payload: "NOT_ADJACENT" };
    }
    if (registry.board.get(x1, y1) === registry.board.get(x2, y2)) {
      registry.invalid += 1;
      return { ok: false, payload: "SAME_COLOR" };
    }
    const snapshot = registry.snapshot();
    registry.board.swap(x1, y1, x2, y2);
    if (!matchMask(registry.board).some((hit) => hit)) {
      registry.board.swap(x1, y1, x2, y2);
      registry.invalid += 1;
      return { ok: false, payload: "NO_MATCH" };
    }
    journal.record(snapshot);
    registry.valid += 1;
    let chain = 0;
    let total = 0;
    while (true) {
      const removed = clearMatches(registry.board);
      if (removed === 0) {
        break;
      }
      chain += 1;
      total += removed;
      registry.score += removed * 100 * chain;
      applyGravity(registry.board);
    }
    registry.cleared += total;
    registry.maxChain = Math.max(registry.maxChain, chain);
    registry.completeSwap(1);
    return {
      ok: true,
      payload: { chain, cleared: total, score: registry.score, moves: registry.movesLeft },
    };
  }

  function undo() {
    if (!registry.hasGame()) {
      return { ok: false, payload: "NO_GAME" };
    }
    if (!journal.restore(registry)) {
      return { ok: false, payload: "EMPTY_HISTORY" };
    }
    registry.undos += 1;
    return {
      ok: true,
      payload: { moves: registry.movesLeft, score: registry.score, cleared: registry.cleared },
    };
  }

  function filterColor(color) {
    if (!registry.hasGame()) {
      return { ok: false, payload: "NO_GAME" };
    }
    if (color < 1 || color > COLOR_COUNT) {
      return { ok: false, payload: "BAD_ARG" };
    }
    return { ok: true, payload: color };
  }

  return { start, swap, undo, filterColor };
}

module.exports = { createOperations };
