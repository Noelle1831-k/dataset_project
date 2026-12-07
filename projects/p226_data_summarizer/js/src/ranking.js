"use strict";

const parser = require("./parser");
const query = require("./query");

function compareRecords(left, right) {
  if (left.value !== right.value) {
    return right.value - left.value;
  }
  return left.rid - right.rid;
}

function ranked(dataset, group, limit) {
  const rows = query.matching(dataset, group);
  rows.sort(compareRecords);
  if (limit < rows.length) {
    return rows.slice(0, limit);
  }
  return rows;
}

function formatRank(position, record) {
  return "RANK " + String(position) + " " + String(record.rid) + " " +
    record.name + " " + String(record.value);
}

function doRank(store, tokens) {
  if (tokens.length !== 3 && tokens.length !== 4) {
    return "ERR SYNTAX";
  }
  const name = tokens[1];
  if (!parser.isIdent(name)) {
    return "ERR BAD_ARG";
  }
  const dataset = store.find(name);
  if (dataset === null) {
    return "ERR NO_DS";
  }
  const limit = parser.parseUint(tokens[2]);
  if (limit === null || limit === 0) {
    return "ERR BAD_ARG";
  }
  let group = null;
  if (tokens.length === 4) {
    group = tokens[3];
    if (!parser.isIdent(group)) {
      return "ERR BAD_ARG";
    }
  }
  const rows = ranked(dataset, group, limit);
  const lines = ["OK RANK " + String(rows.length)];
  for (let index = 0; index < rows.length; index += 1) {
    lines.push(formatRank(index + 1, rows[index]));
  }
  lines.push("END");
  return lines.join("\n");
}

module.exports = { compareRecords, ranked, formatRank, doRank };
