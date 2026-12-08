"use strict";

const lexer = require("./lexer");

const KINDS = ["crop", "animal"];
const SORT_KEYS = ["id", "name", "value"];

function resolveRows(registry, kind) {
  const rows = [];
  if (kind === "crop") {
    for (const plot of registry.plots) {
      if (plot.crop !== "") {
        rows.push({ id: plot.id, name: plot.crop, value: plot.progress });
      }
    }
    return rows;
  }
  for (const pen of registry.pens) {
    if (pen.animal !== "") {
      rows.push({ id: pen.id, name: pen.animal, value: pen.produced });
    }
  }
  return rows;
}

function applyFilters(rows, minimum) {
  const kept = [];
  for (const row of rows) {
    if (row.value >= minimum) {
      kept.push(row);
    }
  }
  return kept;
}

function sortRows(rows, sortKey) {
  const ordered = rows.slice();
  if (sortKey === "name") {
    ordered.sort((left, right) => {
      if (left.name !== right.name) {
        return left.name < right.name ? -1 : 1;
      }
      return left.id - right.id;
    });
  } else if (sortKey === "value") {
    ordered.sort((left, right) => {
      if (left.value !== right.value) {
        return right.value - left.value;
      }
      return left.id - right.id;
    });
  } else {
    ordered.sort((left, right) => left.id - right.id);
  }
  return ordered;
}

function renderRows(rows, kind) {
  const lines = [];
  let total = 0;
  for (const row of rows) {
    total += row.value;
    lines.push(`ROW id=${row.id} kind=${kind} name=${row.name} value=${row.value}`);
  }
  lines.push(`END count=${rows.length} total=${total}`);
  return lines;
}

function handleFilter(registry, pairs) {
  const rawKind = pairs.kind;
  if (rawKind === undefined) {
    throw new lexer.LexError("ERR MISSING_ARG");
  }
  const kind = rawKind.toLowerCase();
  if (!KINDS.includes(kind)) {
    throw new lexer.LexError("ERR BAD_KIND");
  }
  const sortKey = pairs.sort === undefined ? "id" : pairs.sort.toLowerCase();
  if (!SORT_KEYS.includes(sortKey)) {
    throw new lexer.LexError("ERR BAD_SORT");
  }
  const minimum = lexer.optionalInt(pairs, "min", 0, 0, 100000);
  const limit = lexer.optionalInt(pairs, "limit", 0, 0, 50);
  let rows = resolveRows(registry, kind);
  rows = applyFilters(rows, minimum);
  rows = sortRows(rows, sortKey);
  if (limit > 0 && rows.length > limit) {
    rows = rows.slice(0, limit);
  }
  return renderRows(rows, kind);
}

module.exports = { KINDS, SORT_KEYS, resolveRows, applyFilters, sortRows, renderRows, handleFilter };
