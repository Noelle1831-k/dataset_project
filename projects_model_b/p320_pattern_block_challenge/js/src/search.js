"use strict";
// Predicate filtering, deterministic sorting, limit slicing, and hints.

const { LexError, needEnum, needInt, needText } = require("./lexer");
const { KIND_AREA, SORT_VALUES, firstEmpty } = require("./domain");

const STATUS_VALUES = ["placed", "removed", "all"];

function parseReport(args) {
  const kind = needText(args, "kind", "all");
  if (kind !== "all" && !Object.prototype.hasOwnProperty.call(KIND_AREA, kind)) {
    throw new LexError("TYPE");
  }
  const status = needEnum(args, "status", STATUS_VALUES, "all");
  const mode = needEnum(args, "sort", SORT_VALUES, "id");
  const limit = needInt(args, "limit", 0);
  const hint = needInt(args, "hint", 0);
  if (limit < 0 || limit > 1000 || hint < 0 || hint > 1) throw new LexError("BOUNDS");
  return { kind, status, mode, limit, hint };
}

function filterBlocks(game, kind, status) {
  return game.registry.all().filter((block) => {
    if (kind !== "all" && block.kind !== kind) return false;
    if (status !== "all" && block.status !== status) return false;
    return true;
  });
}

function sortBlocks(blocks, mode) {
  const rows = blocks.slice();
  rows.sort((left, right) => {
    if (mode === "area" && left.area !== right.area) return right.area - left.area;
    if (mode === "kind" && left.kind !== right.kind) return left.kind < right.kind ? -1 : 1;
    if (mode === "pos" && left.row !== right.row) return left.row - right.row;
    if (mode === "pos" && left.col !== right.col) return left.col - right.col;
    return left.id - right.id;
  });
  return rows;
}

function query(game, args) {
  const options = parseReport(args);
  let rows = sortBlocks(filterBlocks(game, options.kind, options.status), options.mode);
  if (options.limit > 0) rows = rows.slice(0, options.limit);
  const empty = firstEmpty(game.rows, game.cols, game.registry.occupied());
  return { rows, hint: options.hint, empty };
}

module.exports = { parseReport, filterBlocks, sortBlocks, query };
