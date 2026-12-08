/* Stateful placement, twisting, removal, rollback and scoring service. */
const domain = require("./domain");
const metrics = require("./metrics");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

function createEngine() {
  let initialized = false;
  let rows = 0;
  let cols = 0;
  let mask = [];
  let turn = 0;
  const registry = createRegistry();
  const journal = createJournal();

  function snapshot() {
    return { rows, cols, mask: mask.map((row) => row.slice()),
      shapes: registry.snapshot(), turn };
  }

  function restore(snap) {
    rows = snap.rows;
    cols = snap.cols;
    mask = snap.mask.map((row) => row.slice());
    registry.restore(snap.shapes);
    turn = snap.turn;
    initialized = true;
  }

  function initialize(nextRows, nextCols, nextMask) {
    initialized = true;
    rows = nextRows;
    cols = nextCols;
    mask = nextMask;
    registry.clear();
    journal.clear();
    turn = 0;
    return "OK INIT rows=" + rows + " cols=" + cols +
      " target=" + domain.targetCount(mask);
  }

  function place(pieceId, kind, rot, flip, x, y) {
    if (!domain.SHAPE_KINDS.includes(kind)) {
      return "ERR KIND";
    }
    const cells = domain.shapeCells(kind, rot, flip, x, y);
    if (!domain.cellsInBounds(cells, rows, cols)) {
      return "ERR BOUNDS";
    }
    if (registry.find(pieceId) !== undefined) {
      return "ERR DUP_ID";
    }
    if (registry.collides(cells)) {
      return "ERR COLLISION";
    }
    journal.record(snapshot());
    const shape = { id: pieceId, kind, rot, flip, x, y, cells, n: cells.length };
    registry.add(shape);
    turn += 1;
    return "OK PLACE id=" + pieceId + " cells=" + cells.length +
      " used=" + registry.usedCells() + " turn=" + turn;
  }

  function twist(pieceId, rot, flip) {
    const shape = registry.find(pieceId);
    if (shape === undefined) {
      return "ERR NOT_FOUND";
    }
    const nextRot = rot === undefined ? shape.rot : rot;
    const nextFlip = flip === undefined ? shape.flip : flip;
    const cells = domain.shapeCells(shape.kind, nextRot, nextFlip, shape.x, shape.y);
    if (!domain.cellsInBounds(cells, rows, cols)) {
      return "ERR BOUNDS";
    }
    if (registry.collides(cells, pieceId)) {
      return "ERR COLLISION";
    }
    journal.record(snapshot());
    shape.rot = nextRot;
    shape.flip = nextFlip;
    shape.cells = cells;
    shape.n = cells.length;
    turn += 1;
    return "OK TWIST id=" + pieceId + " rot=" + nextRot + " flip=" + nextFlip +
      " cells=" + cells.length + " used=" + registry.usedCells() + " turn=" + turn;
  }

  function remove(pieceId) {
    const shape = registry.find(pieceId);
    if (shape === undefined) {
      return "ERR NOT_FOUND";
    }
    journal.record(snapshot());
    registry.remove(pieceId);
    turn += 1;
    return "OK REMOVE id=" + pieceId + " freed=" + shape.n +
      " placed=" + registry.count() + " turn=" + turn;
  }

  function evaluate() {
    return metrics.evaluateMetrics(mask, registry.sortedShapes(), registry.count());
  }

  function undo(steps) {
    const batch = journal.rollback(steps);
    if (batch === null) {
      return "ERR EMPTY";
    }
    restore(batch.state);
    return "OK UNDO applied=" + batch.applied + " turn=" + turn +
      " placed=" + registry.count();
  }

  function stateLines() {
    return metrics.renderState(rows, cols, mask, registry.sortedShapes(), turn,
      journal.depth());
  }

  return { initialize, place, twist, remove, evaluate, undo, stateLines,
    isInitialized: () => initialized, getCols: () => cols, getRows: () => rows };
}

module.exports = { createEngine };
