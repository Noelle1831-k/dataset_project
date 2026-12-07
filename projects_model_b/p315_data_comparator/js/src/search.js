"use strict";

const { encodeRow, getRow, orderedIds } = require("./domain");
const { DecodeError, isValidId, parseInteger, parseUnsigned } = require("./lexer");

const FILTER_OPS = ["LT", "LE", "EQ", "NE", "GE", "GT"];

function evaluate(value, op, wanted) {
  if (op === "LT") return value < wanted;
  if (op === "LE") return value <= wanted;
  if (op === "EQ") return value === wanted;
  if (op === "NE") return value !== wanted;
  if (op === "GE") return value >= wanted;
  return value > wanted;
}

function filterRows(dataset, column, op, wanted) {
  const index = column - 1;
  const matches = [];
  for (const rowId of orderedIds(dataset)) {
    if (evaluate(dataset.rows[rowId][index], op, wanted)) matches.push(rowId);
  }
  return matches;
}

function filterCommand(tokens, registry) {
  if (tokens.length !== 5) return ["ERR ARGS"];
  if (!isValidId(tokens[1])) return ["ERR ID"];
  const dataset = registry.get(tokens[1]);
  if (!dataset) return ["ERR NO_DATASET"];
  let column;
  let wanted;
  try {
    column = parseUnsigned(tokens[2], 1, dataset.ncols);
    wanted = parseInteger(tokens[4], -1000000000, 1000000000);
  } catch (exc) {
    if (exc instanceof DecodeError) return [`ERR ${exc.code}`];
    throw exc;
  }
  const op = tokens[3].toUpperCase();
  if (!FILTER_OPS.includes(op)) return ["ERR OP"];
  const matches = filterRows(dataset, column, op, wanted);
  const lines = [`FILTER ${dataset.ident} col=${column} matches=${matches.length}`];
  for (const rowId of matches) {
    lines.push(`ROW ${rowId} ${encodeRow(getRow(dataset, rowId))}`);
  }
  return lines;
}

function compareDatasets(left, right) {
  const leftKeys = orderedIds(left);
  const rightKeys = new Set(orderedIds(right));
  const common = leftKeys.filter((rowId) => rightKeys.has(rowId));
  const onlyLeft = leftKeys.length - common.length;
  const onlyRight = rightKeys.size - common.length;
  let total = 0;
  const columns = [];
  for (let index = 0; index < left.ncols; index += 1) {
    let diffs = 0;
    let maxDelta = 0;
    for (const rowId of common) {
      const delta = Math.abs(left.rows[rowId][index] - right.rows[rowId][index]);
      if (delta !== 0) diffs += 1;
      if (delta > maxDelta) maxDelta = delta;
    }
    total += diffs;
    columns.push([diffs, maxDelta]);
  }
  const lines = [`CMP ${left.ident} ${right.ident} cols=${left.ncols} common=${common.length} ` +
    `only_left=${onlyLeft} only_right=${onlyRight} diffs=${total}`];
  columns.forEach(([diffs, maxDelta], offset) => {
    lines.push(`COL ${offset + 1} diffs=${diffs} maxdelta=${maxDelta}`);
  });
  return lines;
}

function compareCommand(tokens, registry) {
  if (tokens.length !== 3) return ["ERR ARGS"];
  if (!isValidId(tokens[1]) || !isValidId(tokens[2])) return ["ERR ID"];
  const left = registry.get(tokens[1]);
  const right = registry.get(tokens[2]);
  if (!left || !right) return ["ERR NO_DATASET"];
  if (left.ncols !== right.ncols) return ["ERR SHAPE"];
  return compareDatasets(left, right);
}

module.exports = { FILTER_OPS, evaluate, filterRows, filterCommand, compareDatasets, compareCommand };
