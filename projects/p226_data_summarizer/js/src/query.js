"use strict";

const parser = require("./parser");

function matching(dataset, group) {
  if (group === null) {
    return dataset.records.slice();
  }
  const selected = [];
  for (let index = 0; index < dataset.records.length; index += 1) {
    const record = dataset.records[index];
    if (record.group === group) {
      selected.push(record);
    }
  }
  return selected;
}

function formatRow(record) {
  return "ROW " + String(record.rid) + " " + record.name + " " +
    record.group + " " + String(record.value);
}

function doList(store, tokens) {
  if (tokens.length !== 2 && tokens.length !== 3) {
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
  let group = null;
  if (tokens.length === 3) {
    group = tokens[2];
    if (!parser.isIdent(group)) {
      return "ERR BAD_ARG";
    }
  }
  const rows = matching(dataset, group);
  const lines = ["OK LIST " + String(rows.length)];
  for (let index = 0; index < rows.length; index += 1) {
    lines.push(formatRow(rows[index]));
  }
  lines.push("END");
  return lines.join("\n");
}

module.exports = { matching, formatRow, doList };
