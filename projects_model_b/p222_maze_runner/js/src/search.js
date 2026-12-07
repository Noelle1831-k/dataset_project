"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const ops = require("./ops");

const DEFAULT_LIMIT = 200;
const MAX_LIMIT = 1000;

function matches(registry, kind, row, col) {
  const cell = registry.grid[row][col];
  if (kind === domain.STAR) {
    return cell === domain.STAR && registry.hasStar(row, col);
  }
  if (kind === domain.WALL) {
    return cell === domain.WALL;
  }
  return cell === domain.OPEN;
}

function orderKey(mode, origin, row, col, distance) {
  if (mode === "row") {
    return [row, col];
  }
  if (mode === "col") {
    return [col, row];
  }
  return [distance, row, col];
}

function compareCells(left, right) {
  for (let i = 0; i < left.key.length; i += 1) {
    if (left.key[i] !== right.key[i]) {
      return left.key[i] - right.key[i];
    }
  }
  return 0;
}

function runQuery(registry, kv) {
  if (!registry.ready) {
    return ops.failure("NO_INIT");
  }
  if (lexer.rejectUnknownKeys(kv, ["kind", "sort", "limit"])) {
    return ops.failure("BAD_ARG");
  }
  const kind = lexer.parseChoice(kv.kind, domain.KINDS);
  if (kind === null) {
    return ops.failure("BAD_ARG");
  }
  let mode = "dist";
  if (Object.prototype.hasOwnProperty.call(kv, "sort")) {
    mode = lexer.parseChoice(kv.sort, domain.SORTS);
    if (mode === null) {
      return ops.failure("BAD_ARG");
    }
  }
  let limit = DEFAULT_LIMIT;
  if (Object.prototype.hasOwnProperty.call(kv, "limit")) {
    limit = lexer.parseIntStrict(kv.limit, 0, MAX_LIMIT);
    if (limit === null) {
      return ops.failure("BAD_ARG");
    }
  }
  const origin = { row: registry.row, col: registry.col };
  const cells = [];
  for (let row = 0; row < registry.rows; row += 1) {
    for (let col = 0; col < registry.cols; col += 1) {
      if (matches(registry, kind, row, col)) {
        const distance = domain.manhattan(origin, { row, col });
        cells.push({
          key: orderKey(mode, origin, row, col, distance),
          row, col, distance,
        });
      }
    }
  }
  cells.sort(compareCells);
  const shown = cells.slice(0, limit);
  const lines = shown.map((cell) =>
    `CELL r=${cell.row} c=${cell.col} kind=${kind} dist=${cell.distance}`);
  lines.push(`OK QUERY count=${shown.length}`);
  return ops.success(lines);
}

module.exports = { runQuery };
