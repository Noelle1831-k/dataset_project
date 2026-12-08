"use strict";

const { ProtocolError, COL_RE, ID_RE, decodeList } = require("./lexer");

const ST_OK = "OK";
const ST_SYNTAX = "SYNTAX";
const ST_ARG = "ARG";
const ST_NOT_FOUND = "NOT_FOUND";
const ST_RANGE = "RANGE";
const MAX_COLUMNS = 8;
const MAX_SNAPSHOTS = 128;

function checkIdentity(text) {
  if (typeof text !== "string" || !ID_RE.test(text)) {
    throw new ProtocolError(ST_ARG);
  }
  return text;
}

function checkColumns(columns) {
  if (columns.length < 1 || columns.length > MAX_COLUMNS) {
    throw new ProtocolError(ST_ARG);
  }
  if (columns.some((column) => !COL_RE.test(column))) {
    throw new ProtocolError(ST_ARG);
  }
  if (new Set(columns).size !== columns.length) throw new ProtocolError(ST_ARG);
  return columns.slice();
}

function createDataset({ id, name, columns }) {
  return {
    id: checkIdentity(id),
    name: checkIdentity(name),
    columns: checkColumns(columns),
    rows: [],
    version: 1,
  };
}

function tableWidth(dataset) {
  return dataset.columns.length;
}

function addRow(dataset, values) {
  if (values.length !== tableWidth(dataset)) throw new ProtocolError(ST_ARG);
  dataset.rows.push(values.map((value) => Number(value)));
  dataset.version += 1;
}

function replaceRows(dataset, rows) {
  const checked = rows.map((row) => {
    if (row.length !== tableWidth(dataset)) throw new ProtocolError(ST_ARG);
    return row.map((value) => Number(value));
  });
  dataset.rows = checked;
  dataset.version += 1;
}

function copyRows(rows) {
  return rows.map((row) => row.slice());
}

function buildColumns(text) {
  return checkColumns(decodeList(text, MAX_COLUMNS));
}

module.exports = {
  ST_OK, ST_SYNTAX, ST_ARG, ST_NOT_FOUND, ST_RANGE, MAX_COLUMNS, MAX_SNAPSHOTS,
  createDataset, tableWidth, addRow, replaceRows, copyRows, buildColumns,
};
