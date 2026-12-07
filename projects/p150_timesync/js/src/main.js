"use strict";

// Command router and stdin -> stdout execution loop.

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

const ERR_CMD = "ERR CMD";
const ERR_ARGS = "ERR ARGS";
const ERR_RANGE = "ERR RANGE";

function exactArgs(parts, count) {
  return parts.length === count;
}

function dispatch(st, hist, parts) {
  const cmd = parts[0];
  const args = parts.slice(1);
  if (cmd === "ADD") {
    return mutations.doAdd(st, hist, args);
  }
  if (cmd === "UPD") {
    if (!exactArgs(args, 4)) {
      return ERR_ARGS;
    }
    return mutations.doUpd(st, hist, args);
  }
  if (cmd === "DEL") {
    if (!exactArgs(args, 1)) {
      return ERR_ARGS;
    }
    return mutations.doDel(st, hist, args);
  }
  if (cmd === "UNDO") {
    if (!exactArgs(args, 0)) {
      return ERR_ARGS;
    }
    return mutations.doUndo(st, hist, args);
  }
  if (cmd === "LIST") {
    if (!exactArgs(args, 2)) {
      return ERR_ARGS;
    }
    const parsed = query.parseWindow(args);
    if (parsed[0] !== null) {
      return parsed[0];
    }
    const rows = query.rangeScan(st, parsed[1], parsed[2]);
    const lines = ["LIST " + rows.length];
    for (const line of query.formatRows(rows)) {
      lines.push(line);
    }
    return lines.join("\n");
  }
  if (cmd === "TOP") {
    if (!exactArgs(args, 1)) {
      return ERR_ARGS;
    }
    const k = parser.parseUint(args[0]);
    if (k === null) {
      return ERR_RANGE;
    }
    const rows = ranking.topK(st, k);
    const lines = ["TOP " + rows.length];
    for (const task of rows) {
      lines.push([task.tid, task.prio, task.start, task.dur, task.title].join(" "));
    }
    return lines.join("\n");
  }
  if (cmd === "PLAN") {
    if (!exactArgs(args, 2)) {
      return ERR_ARGS;
    }
    const parsed = query.parseWindow(args);
    if (parsed[0] !== null) {
      return parsed[0];
    }
    const plan = ranking.planWindow(st, parsed[1], parsed[2]);
    const lines = ["PLAN " + plan[1] + " " + plan[3] + " " + plan[2]];
    for (const line of query.formatRows(plan[0])) {
      lines.push(line);
    }
    return lines.join("\n");
  }
  if (cmd === "STATS") {
    if (!exactArgs(args, 0)) {
      return ERR_ARGS;
    }
    return analytics.statsReport(st);
  }
  if (cmd === "FIND") {
    if (args.length < 1) {
      return ERR_ARGS;
    }
    const rows = query.keywordScan(st, args.join(" "));
    const lines = ["FIND " + rows.length];
    for (const line of query.formatRows(rows)) {
      lines.push(line);
    }
    return lines.join("\n");
  }
  return ERR_CMD;
}

function run(text) {
  const st = new store.Store();
  const hist = new history.History();
  const out = [];
  const lines = text.split(/\r?\n/);
  for (const line of lines) {
    if (parser.isBlank(line)) {
      continue;
    }
    const parts = parser.tokenize(line);
    if (parts.length === 0) {
      continue;
    }
    if (parts[0] === "QUIT") {
      break;
    }
    const reply = dispatch(st, hist, parts);
    if (reply !== null) {
      out.push(reply);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  run(text);
}

if (require.main === module) {
  main();
}

module.exports = { dispatch, run };
