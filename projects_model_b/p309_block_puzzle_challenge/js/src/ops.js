"use strict";

const { BOARD_SIZE, advanceHand, anyPlacement, clearLines, fits, shapeCells } =
  require("./domain");
const { LexError, ensureKeys, parseIntStrict } = require("./lexer");

function activeRun(registry) {
  const run = registry.active();
  if (run === null) throw new LexError("NO_ACTIVE");
  return run;
}

function initGame(registry, journal, args) {
  ensureKeys(args, ["level", "target"]);
  const level = parseIntStrict(args, "level", true, null, 1, 5);
  const target = parseIntStrict(args, "target", false, 5 + 5 * level, 1, 60);
  registry.abandonActive();
  const run = registry.create(level, target);
  journal.reset();
  return [`OK run=${run.id} level=${run.level} target=${run.target} hand=${run.hand.join(",")}`];
}

function placementError(run, shape, row, col) {
  for (const offset of shapeCells(shape)) {
    const r = row + offset[0];
    const c = col + offset[1];
    if (r < 0 || r >= BOARD_SIZE || c < 0 || c >= BOARD_SIZE) return "BOUNDS";
  }
  if (!fits(run, shape, row, col)) return "OCCUPIED";
  return null;
}

function placeBlock(registry, journal, args) {
  ensureKeys(args, ["slot", "row", "col"]);
  const slot = parseIntStrict(args, "slot", true, null, 0, 2);
  const row = parseIntStrict(args, "row", true, null, 0, 7);
  const col = parseIntStrict(args, "col", true, null, 0, 7);
  const run = activeRun(registry);
  if (run.status !== "active") throw new LexError("GAME_OVER");
  const shape = run.hand[slot];
  const problem = placementError(run, shape, row, col);
  if (problem !== null) throw new LexError(problem);
  journal.capture(run);
  const offsets = shapeCells(shape);
  for (const offset of offsets) run.board[row + offset[0]][col + offset[1]] = 1;
  const base = offsets.length * 2;
  const cleared = clearLines(run);
  run.combo = cleared > 0 ? run.combo + 1 : 0;
  const bonus = 5 * cleared * (cleared + 1);
  const delta = base + bonus;
  run.score += delta;
  run.lines += cleared;
  run.moves += 1;
  run.moveScores.push(delta);
  advanceHand(run, slot);
  if (run.lines >= run.target) run.status = "complete";
  else if (!anyPlacement(run)) run.status = "stuck";
  else run.status = "active";
  return [`OK run=${run.id} move=${run.moves} slot=${slot} shape=${shape} ` +
    `cells=${offsets.length} lines=${cleared} score=${run.score} status=${run.status}`];
}

function undoMoves(registry, journal, args) {
  ensureKeys(args, ["count"]);
  const count = parseIntStrict(args, "count", false, 1, 1, 5);
  const run = activeRun(registry);
  const applied = journal.rollback(run, count);
  if (applied === 0) throw new LexError("UNDO_EMPTY");
  return [`OK undo=${applied} run=${run.id} move=${run.moves} ` +
    `score=${run.score} lines=${run.lines} status=${run.status}`];
}

module.exports = { initGame, placeBlock, undoMoves };
