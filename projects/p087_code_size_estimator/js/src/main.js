"use strict";

const fs = require("fs");
const { parseBatch, parseCount, parseFilter, parseRank } = require("./parser");
const { applyAdd, applyDel, applySet } = require("./mutations");
const { History } = require("./history");
const { Store } = require("./store");
const { filterEntries, listIds } = require("./query");
const { formatRank, rank } = require("./ranking");
const { formatStats, stats } = require("./analytics");

function runMutation(store, history, label, handler, parts) {
  if (history.batchActive) {
    const err = handler(store, parts);
    if (err) {
      return "ERR " + err;
    }
    history.noteBatch();
    return "OK " + label + " " + parts[1];
  }
  const before = store.snapshot();
  const err = handler(store, parts);
  if (err) {
    return "ERR " + err;
  }
  history.record(label, before, store.snapshot());
  return "OK " + label + " " + parts[1];
}

function dispatch(parts, store, history) {
  const cmd = parts[0];
  if (cmd === "ADD") {
    return runMutation(store, history, "ADD", applyAdd, parts);
  }
  if (cmd === "SET") {
    return runMutation(store, history, "SET", applySet, parts);
  }
  if (cmd === "DEL") {
    return runMutation(store, history, "DEL", applyDel, parts);
  }
  if (cmd === "LIST") {
    const [err, flt] = parseFilter(parts);
    if (err) {
      return "ERR " + err;
    }
    const ids = listIds(store, flt[0], flt[1]);
    if (ids.length === 0) {
      return "OK LIST 0";
    }
    return "OK LIST " + ids.length + " " + ids.join(" ");
  }
  if (cmd === "RANK") {
    const [err, arg] = parseRank(parts);
    if (err) {
      return "ERR " + err;
    }
    return formatRank(rank(store, arg[0], arg[1]), arg[1]);
  }
  if (cmd === "STATS") {
    const [err, flt] = parseFilter(parts);
    if (err) {
      return "ERR " + err;
    }
    return formatStats(stats(filterEntries(store, flt[0], flt[1])));
  }
  if (cmd === "BATCH") {
    const [err, action] = parseBatch(parts);
    if (err) {
      return "ERR " + err;
    }
    if (action === "BEGIN") {
      if (!history.begin(store)) {
        return "ERR BATCH";
      }
      return "OK BATCH BEGIN";
    }
    if (action === "COMMIT") {
      const count = history.commit(store);
      if (count === null) {
        return "ERR NO_BATCH";
      }
      return "OK BATCH COMMIT " + count;
    }
    const count = history.rollback(store);
    if (count === null) {
      return "ERR NO_BATCH";
    }
    return "OK BATCH ROLLBACK " + count;
  }
  if (cmd === "UNDO" || cmd === "REDO") {
    if (history.batchActive) {
      return "ERR BATCH";
    }
    const [err, count] = parseCount(parts);
    if (err) {
      return "ERR " + err;
    }
    if (cmd === "UNDO") {
      const done = history.undo(store, count);
      if (done === 0) {
        return "ERR NO_UNDO";
      }
      return "OK UNDO " + done;
    }
    const done = history.redo(store, count);
    if (done === 0) {
      return "ERR NO_REDO";
    }
    return "OK REDO " + done;
  }
  if (cmd === "HISTORY") {
    if (parts.length !== 1) {
      return "ERR ARGS";
    }
    const [undoDepth, redoDepth, last] = history.status();
    return "OK HISTORY undo=" + undoDepth + " redo=" + redoDepth + " last=" + last;
  }
  return "ERR CMD";
}

function runStream(lines) {
  const store = new Store();
  const history = new History();
  const outputs = [];
  for (const raw of lines) {
    const line = raw.trim();
    if (!line) {
      continue;
    }
    const parts = line.split(/\s+/);
    if (parts[0] === "QUIT") {
      break;
    }
    outputs.push(dispatch(parts, store, history));
  }
  return outputs;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const outputs = runStream(data.split("\n"));
  if (outputs.length > 0) {
    process.stdout.write(outputs.join("\n") + "\n");
  }
}

main();

module.exports = { dispatch, runStream, runMutation, main };
