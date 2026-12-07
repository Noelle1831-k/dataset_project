"use strict";
// Stateful mutation policies, counters, validation and replay coordination.
const { buildCells, inBounds, validSymbol } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { bestHint, totalCandidates } = require("./search");
const { calculateScore, formatCheck, formatStats } = require("./metrics");

class OperationError extends Error {
  constructor(code) { super(code); this.code = code; }
}

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();
  const state = { difficulty: "EASY", moves: 0, hints: 0, undos: 0 };

  function counters() { return { moves: state.moves, hints: state.hints, undos: state.undos }; }
  function restoreCounters(saved) { state.moves = saved.moves; state.hints = saved.hints; state.undos = saved.undos; }
  function initState(difficulty) {
    state.difficulty = difficulty; state.moves = 0; state.hints = 0; state.undos = 0;
    registry.loadCells(buildCells(difficulty)); journal.clear();
  }

  function init(args) {
    const difficulty = args.DIFFICULTY || "EASY";
    initState(difficulty);
    const filled = registry.filled();
    return `OK INIT difficulty=${difficulty.toLowerCase()} givens=${filled} filled=${filled}`;
  }

  function place(args) {
    const { R: row, C: col, V: value } = args;
    if (!inBounds(row, col)) throw new OperationError("ERR_SCOPE");
    if (!validSymbol(value)) throw new OperationError("ERR_ARG");
    if (registry.isGiven(row, col)) throw new OperationError("ERR_FIXED");
    if (registry.occupied(row, col)) throw new OperationError("ERR_OCCUPIED");
    if (registry.wouldConflict(row, col, value)) throw new OperationError("ERR_CONFLICT");
    journal.record(registry, counters()); registry.assign(row, col, value); state.moves += 1;
    return `OK PLACE r=${row} c=${col} v=${value} filled=${registry.filled()} errors=${registry.conflictUnits()}`;
  }

  function remove(args) {
    const { R: row, C: col } = args;
    if (!inBounds(row, col)) throw new OperationError("ERR_SCOPE");
    if (registry.isGiven(row, col)) throw new OperationError("ERR_FIXED");
    if (!registry.occupied(row, col)) throw new OperationError("ERR_EMPTY_CELL");
    journal.record(registry, counters()); registry.clearCell(row, col); state.moves += 1;
    return `OK REMOVE r=${row} c=${col} filled=${registry.filled()} errors=${registry.conflictUnits()}`;
  }

  function hint() {
    const choice = bestHint(registry);
    if (choice === null) throw new OperationError("ERR_NO_HINT");
    journal.record(registry, counters()); state.hints += 1;
    return `OK HINT r=${choice.row} c=${choice.col} v=${choice.value} candidates=${choice.candidates}`;
  }

  function undo(args) {
    const amount = args.N === undefined ? 1 : args.N;
    if (amount < 1) throw new OperationError("ERR_ARG");
    let restored = 0;
    for (let i = 0; i < amount; i += 1) {
      const snapshot = journal.pop();
      if (snapshot === null) break;
      registry.restoreGrid(snapshot.grid); restoreCounters(snapshot.counters);
      state.undos += 1; restored += 1;
    }
    if (restored === 0) throw new OperationError("ERR_EMPTY");
    return `OK UNDO n=${restored} history=${journal.size()} moves=${state.moves}`;
  }

  function report() {
    const filled = registry.filled();
    const errors = registry.conflictUnits();
    const candidates = totalCandidates(registry);
    const solved = filled === 81 && errors === 0;
    const score = calculateScore(filled, state.difficulty, state.moves, state.hints, state.undos, solved);
    return { filled, errors, candidates, solved, score };
  }

  function check() {
    const summary = report();
    const status = summary.errors > 0 ? "conflict" : (summary.filled === 81 ? "solved" : "progress");
    return formatCheck(status, summary.filled, summary.errors, summary.candidates, summary.score);
  }

  function stats() {
    const summary = report();
    return formatStats(state.difficulty, summary.filled, summary.errors, summary.candidates,
      state.moves, state.hints, state.undos, summary.score, summary.solved);
  }

  initState("EASY");
  return { init, place, remove, hint, undo, check, stats };
}

module.exports = { OperationError, createEngine };
