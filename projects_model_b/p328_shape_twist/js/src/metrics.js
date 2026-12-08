/* Exact integer fit statistics and canonical response formatters. */
const { collectCells, scanSilhouette } = require("./search");

function evaluateMetrics(mask, shapes, placed) {
  const targetCells = scanSilhouette(mask);
  const target = targetCells.length;
  const occupied = collectCells(shapes);
  const targetSet = new Set(targetCells);
  let covered = 0;
  for (const cell of targetCells) {
    if (occupied.has(cell)) {
      covered += 1;
    }
  }
  let overshoot = 0;
  for (const cell of occupied) {
    if (!targetSet.has(cell)) {
      overshoot += 1;
    }
  }
  const missing = target - covered;
  const raw = 1000 * covered - 600 * overshoot - 200 * missing;
  const score = raw <= 0 ? 0 : Math.min(1000, Math.floor(raw / target));
  const solved = covered === target && overshoot === 0 && missing === 0 ? 1 : 0;
  return "OK EVAL score=" + score + " covered=" + covered + " target=" + target +
    " overshoot=" + overshoot + " missing=" + missing + " placed=" + placed +
    " solved=" + solved;
}

function shapeLine(shape) {
  return "SHAPE id=" + shape.id + " kind=" + shape.kind + " rot=" + shape.rot +
    " flip=" + shape.flip + " x=" + shape.x + " y=" + shape.y +
    " cells=" + shape.n;
}

function renderState(rows, cols, mask, shapes, turn, history) {
  const lines = ["STATE rows=" + rows + " cols=" + cols + " target=" +
    scanSilhouette(mask).length + " placed=" + shapes.length + " turn=" + turn +
    " history=" + history];
  for (const shape of shapes) {
    lines.push(shapeLine(shape));
  }
  return lines;
}

module.exports = { evaluateMetrics, shapeLine, renderState };
