// Predicate scans and deterministic top-k selection.
const domain = require("./domain");
const lexer = require("./lexer");
const OPS = ["eq", "ne", "lt", "le", "gt", "ge"];

function decodePredicate(column, op, text) {
  if (!OPS.includes(op)) return { code: "ERR ARG", value: null };
  if (column.kind === domain.INT) {
    const value = lexer.parseIntToken(text);
    return value === null ? { code: "ERR TYPE", value: null } : { code: "OK", value };
  }
  if (op !== "eq" && op !== "ne") return { code: "ERR ARG", value: null };
  if (column.kind === domain.BOOL) {
    const value = lexer.parseBool(text);
    return value === null ? { code: "ERR TYPE", value: null } : { code: "OK", value };
  }
  return lexer.validString(text)
    ? { code: "OK", value: text } : { code: "ERR TYPE", value: null };
}

function cellMatches(cell, kind, op, wanted) {
  if (kind === domain.INT) {
    const left = Number(cell);
    const right = Number(wanted);
    if (op === "eq") return left === right;
    if (op === "ne") return left !== right;
    if (op === "lt") return left < right;
    if (op === "le") return left <= right;
    if (op === "gt") return left > right;
    return left >= right;
  }
  return op === "eq" ? cell === wanted : cell !== wanted;
}

function filterRows(registry, ident, columnName, op, text) {
  const dataset = registry.get(ident);
  if (dataset === undefined) return { result: "ERR NOT_FOUND", rows: [] };
  const column = dataset.column(columnName);
  if (column === undefined) return { result: "ERR NOT_FOUND", rows: [] };
  const predicate = decodePredicate(column, op, text);
  if (predicate.code !== "OK") return { result: predicate.code, rows: [] };
  const index = dataset.columns.findIndex((col) => col.name === column.name);
  const rows = [];
  for (let r = 0; r < dataset.rows.length; r += 1) {
    if (cellMatches(dataset.rows[r][index], column.kind, op, predicate.value)) {
      rows.push(`ROW row=${r} data=${dataset.joined(dataset.rows[r])}`);
    }
  }
  return { result: `OK FILTER id=${ident} col=${columnName} matched=${rows.length}`, rows };
}

function rankRows(registry, ident, columnName, kText) {
  const dataset = registry.get(ident);
  if (dataset === undefined) return { result: "ERR NOT_FOUND", rows: [] };
  const column = dataset.column(columnName);
  const k = lexer.parseIntToken(kText, 1, 1000);
  if (column === undefined) return { result: "ERR NOT_FOUND", rows: [] };
  if (column.kind !== domain.INT) return { result: "ERR TYPE", rows: [] };
  if (k === null) return { result: "ERR ARG", rows: [] };
  if (dataset.rows.length === 0) return { result: "ERR EMPTY", rows: [] };
  const index = dataset.columns.findIndex((col) => col.name === column.name);
  const ordered = dataset.rows.map((row, rowIndex) => ({
    row, rowIndex, value: Number(row[index]),
  }));
  ordered.sort((a, b) => (b.value - a.value) || (a.rowIndex - b.rowIndex));
  const rows = [];
  const shown = Math.min(k, ordered.length);
  for (let p = 0; p < shown; p += 1) {
    const item = ordered[p];
    rows.push(`RANK pos=${p + 1} row=${item.rowIndex} value=${item.row[index]}`);
  }
  return { result: `OK RANK id=${ident} col=${columnName} shown=${rows.length}`, rows };
}

module.exports = { OPS, filterRows, rankRows };
