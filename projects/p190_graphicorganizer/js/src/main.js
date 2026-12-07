"use strict";

const fs = require("fs");
const { splitFields, parseElement, parseLayer, parseRank } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const { addElement, updateElement, deleteElement, applyUndo } = require("./mutations");
const { listItems } = require("./query");
const { rankSummary } = require("./ranking");
const { computeOverlap, computeStats } = require("./analytics");

function runCommand(command, args, store, history, out) {
  if (command === "QUIT") {
    return false;
  }
  if (command === "ADD" || command === "UPDATE") {
    const parsed = parseElement(args);
    if (parsed.error !== null) {
      out.push("ERR " + parsed.error);
      return true;
    }
    const error = command === "ADD"
      ? addElement(store, history, parsed.item)
      : updateElement(store, history, parsed.item);
    if (error !== null) {
      out.push("ERR " + error);
    } else {
      out.push("OK " + command + " " + parsed.item.id);
    }
    return true;
  }
  if (command === "DELETE") {
    if (args.length !== 1) {
      out.push("ERR SYNTAX");
      return true;
    }
    const error = deleteElement(store, history, args[0]);
    if (error !== null) {
      out.push("ERR " + error);
    } else {
      out.push("OK DELETE " + args[0]);
    }
    return true;
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      out.push("ERR SYNTAX");
      return true;
    }
    const undone = applyUndo(store, history);
    if (undone === null) {
      out.push("ERR UNDO_EMPTY");
    } else {
      out.push("OK UNDO " + undone[0] + " " + undone[1]);
    }
    return true;
  }
  if (command === "LIST") {
    const parsed = parseLayer(args);
    if (parsed.error !== null) {
      out.push("ERR " + parsed.error);
      return true;
    }
    const items = listItems(store, parsed.layer);
    out.push("LIST " + String(items.length));
    for (const item of items) {
      out.push(item.id + " " + String(item.x) + " " + String(item.y) + " " +
        String(item.w) + " " + String(item.h) + " " + String(item.layer) +
        " " + item.label);
    }
    return true;
  }
  if (command === "TOP") {
    const parsed = parseRank(args);
    if (parsed.error !== null) {
      out.push("ERR " + parsed.error);
      return true;
    }
    const rows = rankSummary(store.ordered(), parsed.limit);
    out.push("TOP " + String(rows.length));
    for (const row of rows) {
      out.push(String(row[0]) + " " + row[1] + " " + String(row[2]));
    }
    return true;
  }
  if (command === "OVERLAP") {
    if (args.length !== 0) {
      out.push("ERR SYNTAX");
      return true;
    }
    const result = computeOverlap(store);
    out.push("OVERLAP " + String(result.pairs) + " " + String(result.total) +
      " " + String(result.max));
    if (result.best !== null) {
      out.push("PAIR " + result.best[0] + " " + result.best[1] + " " +
        String(result.best[2]));
    }
    return true;
  }
  if (command === "STATS") {
    if (args.length !== 0) {
      out.push("ERR SYNTAX");
      return true;
    }
    const summary = computeStats(store);
    out.push("STATS " + String(summary.count) + " " + String(summary.total) +
      " " + String(summary.mean) + " " + String(summary.minx) + " " +
      String(summary.miny) + " " + String(summary.maxx) + " " +
      String(summary.maxy) + " " + String(summary.layers.length));
    for (const entry of summary.layers) {
      out.push("LAYER " + String(entry[0]) + " " + String(entry[1]));
    }
    return true;
  }
  out.push("ERR COMMAND");
  return true;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = text.split(/\r?\n/);
  const store = new Store();
  const history = new History();
  const out = [];
  let running = true;
  for (const line of lines) {
    if (!line.trim()) {
      continue;
    }
    const fields = splitFields(line);
    if (fields.length === 0 || fields[0] === "") {
      continue;
    }
    running = runCommand(fields[0].toUpperCase(), fields.slice(1),
      store, history, out);
    if (!running) {
      break;
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

main();
