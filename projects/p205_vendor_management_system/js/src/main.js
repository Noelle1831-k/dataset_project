"use strict";

const fs = require("fs");

const parser = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const { addVendor, deleteVendor, reviewVendor, updateVendor } = require("./mutations");
const { alertVendors, findVendor, listByTier } = require("./query");
const { topVendors } = require("./ranking");
const { formatRows, reportLines } = require("./analytics");

function handleAdd(store, history, tokens) {
  const result = parser.parseAdd(tokens);
  if (result.error !== null) {
    return [result.error];
  }
  const vendor = result.value;
  if (store.has(vendor.id)) {
    return ["ERR DUP"];
  }
  history.record(store);
  addVendor(store, vendor);
  return ["OK ADD " + vendor.id];
}

function handleUpdate(store, history, tokens) {
  const result = parser.parseUpdate(tokens);
  if (result.error !== null) {
    return [result.error];
  }
  const payload = result.value;
  if (!store.has(payload.id)) {
    return ["ERR NOTFOUND"];
  }
  history.record(store);
  updateVendor(store, payload.id, payload.field, payload.value);
  return ["OK UPD " + payload.id];
}

function handleDelete(store, history, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const result = parser.parseId(tokens[1]);
  if (result.error !== null) {
    return [result.error];
  }
  if (!store.has(result.value)) {
    return ["ERR NOTFOUND"];
  }
  history.record(store);
  deleteVendor(store, result.value);
  return ["OK DEL " + result.value];
}

function handleReview(store, history, tokens) {
  const result = parser.parseReview(tokens);
  if (result.error !== null) {
    return [result.error];
  }
  const payload = result.value;
  if (findVendor(store, payload.id) === null) {
    return ["ERR NOTFOUND"];
  }
  history.record(store);
  const score = reviewVendor(store, payload.id, payload.delta);
  return ["OK REVIEW " + payload.id + " " + score];
}

function handleTop(store, tokens) {
  const result = parser.parseTop(tokens);
  if (result.error !== null) {
    return [result.error];
  }
  const payload = result.value;
  const rows = topVendors(store, payload.limit, payload.tier);
  const lines = ["TOP " + rows.length];
  return lines.concat(formatRows(rows));
}

function handleList(store, tokens) {
  const result = parser.parseList(tokens);
  if (result.error !== null) {
    return [result.error];
  }
  const rows = listByTier(store, result.value);
  const lines = ["LIST " + rows.length];
  return lines.concat(formatRows(rows));
}

function handleAlerts(store, tokens) {
  const result = parser.parseAlerts(tokens);
  if (result.error !== null) {
    return [result.error];
  }
  const rows = alertVendors(store);
  const lines = ["ALERTS " + rows.length];
  return lines.concat(formatRows(rows));
}

function handleUndo(store, history, tokens) {
  if (tokens.length !== 1) {
    return ["ERR SYNTAX"];
  }
  if (history.undo(store)) {
    return ["OK UNDO"];
  }
  return ["ERR EMPTY"];
}

function dispatch(store, history, tokens) {
  const command = tokens[0].toUpperCase();
  if (command === "ADD") {
    return handleAdd(store, history, tokens);
  }
  if (command === "UPD") {
    return handleUpdate(store, history, tokens);
  }
  if (command === "DEL") {
    return handleDelete(store, history, tokens);
  }
  if (command === "REVIEW") {
    return handleReview(store, history, tokens);
  }
  if (command === "TOP") {
    return handleTop(store, tokens);
  }
  if (command === "LIST") {
    return handleList(store, tokens);
  }
  if (command === "ALERTS") {
    return handleAlerts(store, tokens);
  }
  if (command === "UNDO") {
    return handleUndo(store, history, tokens);
  }
  if (command === "REPORT") {
    if (tokens.length !== 1) {
      return ["ERR SYNTAX"];
    }
    return reportLines(store);
  }
  return ["ERR SYNTAX"];
}

function run(input) {
  const store = new Store();
  const history = new History();
  const output = [];
  const lines = input.split(/\r?\n/);
  for (let index = 0; index < lines.length; index++) {
    const tokens = parser.tokenize(lines[index]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      if (tokens.length !== 1) {
        output.push("ERR SYNTAX");
        continue;
      }
      break;
    }
    const produced = dispatch(store, history, tokens);
    for (let cursor = 0; cursor < produced.length; cursor++) {
      output.push(produced[cursor]);
    }
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const output = run(input);
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();
