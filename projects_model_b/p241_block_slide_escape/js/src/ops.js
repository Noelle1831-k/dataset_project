"use strict";

const {
  Board, DIRECTIONS, ESCAPED, MAX_BLOCKS, MAX_SIZE, MIN_SIZE, inBounds,
  snapToExit, validateCoord
} = require("./domain");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

function createOperationEngine() {
  let board = null;
  let registry = createRegistry();
  const journal = createJournal();

  function initialize(width, height, start, exitPosition) {
    if (width < MIN_SIZE || width > MAX_SIZE || height < MIN_SIZE || height > MAX_SIZE) {
      return "INIT_BOUNDS";
    }
    const draft = new Board(width, height, start, exitPosition);
    if (!inBounds(draft, start[0], start[1]) || !inBounds(draft, exitPosition[0], exitPosition[1])) {
      return "INIT_COORD";
    }
    if (start[0] === exitPosition[0] && start[1] === exitPosition[1]) return "INIT_SAME";
    board = draft;
    registry = createRegistry();
    journal.clear();
    return null;
  }

  function place(row, col) {
    if (board === null) return { reason: "NO_INIT", blockId: null };
    if (board.status === ESCAPED) return { reason: "GAME_OVER", blockId: null };
    if (!inBounds(board, row, col)) return { reason: "PLACE_BOUNDS", blockId: null };
    const reason = validateCoord(board, row, col);
    if (reason !== null) return { reason, blockId: null };
    if (registry.at(row, col) !== null) return { reason: "PLACE_OCCUPIED", blockId: null };
    if (registry.count() >= MAX_BLOCKS) return { reason: "PLACE_LIMIT", blockId: null };
    journal.record("PLACE", 0, board, registry);
    const blockId = registry.add(row, col);
    return { reason: null, blockId };
  }

  function move(direction) {
    if (board === null) return { reason: "NO_INIT", move: null };
    if (board.status === ESCAPED) return { reason: "GAME_OVER", move: null };
    const delta = DIRECTIONS[direction.toUpperCase()];
    if (delta === undefined) return { reason: "MOVE_ARGS", move: null };
    const row = board.player[0];
    const col = board.player[1];
    const nr = row + delta[0];
    const nc = col + delta[1];
    if (!inBounds(board, nr, nc)) return { reason: "MOVE_WALL", move: null };
    const firstBlock = registry.at(nr, nc);
    if (firstBlock === null) {
      const score = 10 + ((nr === board.exit[0] && nc === board.exit[1]) ? 100 : 0);
      journal.record("MOVE", score, board, registry);
      board.player = [nr, nc];
      board.moves += 1;
      snapToExit(board);
      return { reason: null, move: { row: nr, col: nc, shifted: 0 } };
    }
    const chain = [];
    let cr = nr;
    let cc = nc;
    while (inBounds(board, cr, cc) && registry.at(cr, cc) !== null) {
      chain.push(registry.at(cr, cc));
      cr += delta[0];
      cc += delta[1];
    }
    if (!inBounds(board, cr, cc)) return { reason: "MOVE_BLOCKED", move: null };
    if (cr === board.exit[0] && cc === board.exit[1]) {
      return { reason: "MOVE_BLOCKED", move: null };
    }
    journal.record("MOVE", 10 + 5 * chain.length, board, registry);
    registry.moveChain(chain, delta[0], delta[1]);
    board.player = [nr, nc];
    board.moves += 1;
    board.pushes += 1;
    board.shifts += chain.length;
    snapToExit(board);
    return { reason: null, move: { row: nr, col: nc, shifted: chain.length } };
  }

  function undo(count) {
    if (board === null) return { reason: "NO_INIT", actual: 0 };
    const result = journal.rewind(count);
    if (result === null) return { reason: "UNDO_EMPTY", actual: 0 };
    const priorUndos = board.undos;
    board = result.entry.board.clone();
    registry.restore(result.entry.registry);
    board.undos = priorUndos + result.actual;
    return { reason: null, actual: result.actual };
  }

  return {
    initialize,
    place,
    move,
    undo,
    getBoard: () => board,
    getRegistry: () => registry,
    getJournal: () => journal
  };
}

module.exports = { createOperationEngine };
