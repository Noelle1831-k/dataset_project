// Dataset entities, schema parsing, and cell conversion rules.
const lexer = require("./lexer");
const INT = "int";
const STR = "str";
const BOOL = "bool";
const MAX_DATASETS = 64;
const MAX_COLS = 8;
const MAX_ROWS = 200;

function createColumn(name, kind) {
  return { name, kind };
}

function createDataset(ident, format, columns) {
  const dataset = {
    ident,
    format,
    columns: columns.slice(),
    rows: [],
    column(name) {
      for (let i = 0; i < this.columns.length; i += 1) {
        if (this.columns[i].name === name) return this.columns[i];
      }
      return undefined;
    },
    joined(row) {
      return row.join("|");
    },
  };
  return dataset;
}

function parseSchema(text) {
  const parts = lexer.splitList(text);
  if (parts.length === 0 || parts.length > MAX_COLS) return null;
  const columns = [];
  const seen = new Set();
  for (let i = 0; i < parts.length; i += 1) {
    const fields = parts[i].split(":");
    if (fields.length !== 2) return null;
    const name = lexer.parseName(fields[0], 12);
    const kind = lexer.parseType(fields[1]);
    if (name === null || kind === null || seen.has(name)) return null;
    seen.add(name);
    columns.push(createColumn(name, kind));
  }
  return columns;
}

function canonicalCell(token, kind) {
  if (kind === INT) {
    const value = lexer.parseIntToken(token);
    return value === null ? null : String(value);
  }
  if (kind === BOOL) return lexer.parseBool(token);
  if (kind === STR) return lexer.validString(token) ? token : null;
  return null;
}

function convertCell(cell, sourceKind, targetKind) {
  if (sourceKind === targetKind) return cell;
  if (targetKind === INT) {
    if (sourceKind === BOOL) return cell === "true" ? "1" : "0";
    const value = lexer.parseIntToken(cell);
    return value === null ? null : String(value);
  }
  if (targetKind === BOOL) return lexer.parseBool(cell);
  if (targetKind === STR) {
    if (sourceKind === BOOL) return cell;
    return lexer.validString(cell) ? cell : null;
  }
  return null;
}

module.exports = {
  INT, STR, BOOL, MAX_DATASETS, MAX_COLS, MAX_ROWS,
  createColumn, createDataset, parseSchema, canonicalCell, convertCell,
};
