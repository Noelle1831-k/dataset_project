"use strict";

const {
  InputError, requireExact, rejectArgs, intArg, idArg, parseKind,
} = require("./lexer");
const {
  STAGED, createPiece, potentialPoints, checkInvariants,
} = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { runQuery } = require("./search");
const { evaluateMetrics, formatEval, evaluateStats, formatStats } = require("./metrics");

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();
  let initialized = false;
  let rows = 0;
  let cols = 0;
  let budget = 0;
  let remaining = 0;
  let goal = 0;
  let score = 0;
  let moves = 0;

  function ready() {
    if (!initialized) {
      throw new InputError("NO_INIT");
    }
  }

  function init(args) {
    requireExact(args, ["rows", "cols", "budget", "goal"]);
    const nextRows = intArg(args, "rows", 2, 16);
    const nextCols = intArg(args, "cols", 2, 16);
    const nextBudget = intArg(args, "budget", 1, 500);
    const nextGoal = intArg(args, "goal", 0, 100000);
    registry.reset(nextRows, nextCols);
    journal.reset();
    initialized = true;
    rows = nextRows;
    cols = nextCols;
    budget = nextBudget;
    remaining = nextBudget;
    goal = nextGoal;
    score = 0;
    moves = 0;
    return [`OK INIT rows=${rows} cols=${cols} budget=${budget} goal=${goal}`];
  }

  function add(args) {
    ready();
    requireExact(args, ["id", "x", "y", "value", "cost", "kind"]);
    const pieceId = idArg(args);
    const x = intArg(args, "x", 0, rows - 1);
    const y = intArg(args, "y", 0, cols - 1);
    const value = intArg(args, "value", 1, 999);
    const cost = intArg(args, "cost", 1, 200);
    const kind = parseKind(args.kind);
    const piece = createPiece(pieceId, x, y, value, cost, kind);
    checkInvariants(piece, rows, cols);
    registry.add(piece);
    journal.record("ADD", pieceId, moves);
    return [`OK ADD id=${pieceId} x=${x} y=${y} value=${value} cost=${cost} ` +
      `kind=${kind} points=${potentialPoints(piece)} status=STAGED`];
  }

  function play(args) {
    ready();
    requireExact(args, ["id"]);
    const pieceId = idArg(args);
    const piece = registry.find(pieceId);
    if (piece === undefined) {
      throw new InputError("NOT_FOUND");
    }
    if (piece.status !== STAGED) {
      throw new InputError("STATE");
    }
    if (registry.cellOwner(piece.x, piece.y) !== undefined) {
      throw new InputError("OCCUPIED");
    }
    if (piece.cost > remaining) {
      throw new InputError("BUDGET");
    }
    journal.push({ pieceId, budgetRemaining: remaining, score, moves });
    registry.reserve(piece);
    remaining -= piece.cost;
    score += potentialPoints(piece);
    moves += 1;
    piece.playedTick = moves;
    journal.record("PLAY", pieceId, moves);
    return [`OK PLAY id=${pieceId} tick=${moves} score=${score} ` +
      `budget_remaining=${remaining}`];
  }

  function undo(args) {
    ready();
    rejectArgs(args);
    const frame = journal.pop();
    if (frame === undefined) {
      throw new InputError("EMPTY");
    }
    const piece = registry.find(frame.pieceId);
    if (piece === undefined) {
      throw new InputError("EMPTY");
    }
    registry.release(piece);
    remaining = frame.budgetRemaining;
    score = frame.score;
    moves = frame.moves;
    journal.record("UNDO", piece.id, moves);
    return [`OK UNDO id=${piece.id} tick=${moves} score=${score} ` +
      `budget_remaining=${remaining}`];
  }

  function evaluate(args) {
    ready();
    rejectArgs(args);
    return [formatEval(evaluateMetrics(engine))];
  }

  function query(args) {
    ready();
    return runQuery(registry, args);
  }

  function stats(args) {
    ready();
    rejectArgs(args);
    return [formatStats(evaluateStats(engine))];
  }

  const engine = {
    registry,
    init,
    add,
    play,
    undo,
    evaluate,
    query,
    stats,
    get rows() { return rows; },
    get cols() { return cols; },
    get budget() { return budget; },
    get remaining() { return remaining; },
    get goal() { return goal; },
    get score() { return score; },
    get moves() { return moves; },
  };
  return engine;
}

module.exports = { createEngine };
