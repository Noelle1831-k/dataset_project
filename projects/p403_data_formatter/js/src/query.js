"use strict";

const parser = require("./parser");

function formatRow(record) {
  return "ROW " + record.id + " " + record.name + " " + record.score + " " +
    record.city + " " + record.active;
}

function compare(left, right, op) {
  if (op === "EQ") {
    return left === right;
  }
  if (op === "NE") {
    return left !== right;
  }
  if (op === "LT") {
    return left < right;
  }
  if (op === "LE") {
    return left <= right;
  }
  if (op === "GT") {
    return left > right;
  }
  if (op === "GE") {
    return left >= right;
  }
  return false;
}

function queryRecords(store, args) {
  if (args.length === 1 && args[0] === "ALL") {
    const rows = store.allRecords();
    return rows.map(formatRow).concat(["COUNT " + rows.length]);
  }
  if (args.length !== 3) {
    return ["ERR ARGS"];
  }
  const field = args[0];
  const op = args[1].toUpperCase();
  const text = args[2];
  if (!parser.OPS.includes(op)) {
    return ["ERR ARGS"];
  }
  let value;
  if (parser.NUM_FIELDS.includes(field)) {
    value = parser.parseInteger(text);
    if (value === null) {
      return ["ERR VALUE"];
    }
  } else if (parser.STR_FIELDS.includes(field)) {
    if (!(op === "EQ" || op === "NE")) {
      return ["ERR ARGS"];
    }
    if (!parser.isWord(text)) {
      return ["ERR VALUE"];
    }
    value = text;
  } else {
    return ["ERR ARGS"];
  }
  const matches = [];
  for (const record of store.allRecords()) {
    if (compare(record[field], value, op)) {
      matches.push(formatRow(record));
    }
  }
  matches.push("COUNT " + matches.length);
  return matches;
}

module.exports = { formatRow, compare, queryRecords };
