"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function renderStat(state, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const fid = parser.parseId(args[0]);
  if (fid === null) {
    return ["ERR ARG"];
  }
  const report = query.statReport(state, fid);
  if (report === null) {
    return ["ERR NOT_FOUND"];
  }
  return [
    "OK " +
      report.id +
      " " +
      report.path +
      " " +
      report.own +
      " " +
      report.files +
      " " +
      report.total +
      " " +
      report.totalFiles +
      " " +
      report.depth +
      " " +
      report.children +
      " " +
      report.descendants,
  ];
}

function renderTop(state, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const count = parser.parseInteger(args[0]);
  if (count === null || count <= 0) {
    return ["ERR ARG"];
  }
  const rows = ranking.topK(state, count);
  const lines = ["OK " + rows.length];
  for (const row of rows) {
    lines.push(row[0].id + " " + row[3] + " " + row[1] + " " + row[2]);
  }
  return lines;
}

function renderRange(state, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const low = parser.parseNonneg(args[0]);
  const high = parser.parseNonneg(args[1]);
  if (low === null || high === null) {
    return ["ERR ARG"];
  }
  if (low > high) {
    return ["ERR RANGE"];
  }
  const rows = query.rangeScan(state, low, high);
  const lines = ["OK " + rows.length];
  for (const row of rows) {
    lines.push(row[0].id + " " + row[1] + " " + row[0].size + " " + row[0].files);
  }
  return lines;
}

function dispatch(state, tokens) {
  const command = parser.commandOf(tokens);
  const args = tokens.slice(1);
  if (command === "ADD") {
    return mutations.doAdd(state, args);
  }
  if (command === "UPD") {
    return mutations.doUpdate(state, args);
  }
  if (command === "DEL") {
    return mutations.doDelete(state, args);
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return history.undo(state);
  }
  if (command === "STAT") {
    return renderStat(state, args);
  }
  if (command === "TOP") {
    return renderTop(state, args);
  }
  if (command === "RANGE") {
    return renderRange(state, args);
  }
  if (command === "AGG") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return analytics.formatAgg(state);
  }
  return ["ERR CMD"];
}

function run(text) {
  const state = store.newState();
  const lines = text.split("\n");
  for (const raw of lines) {
    const tokens = parser.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (parser.commandOf(tokens) === "QUIT") {
      break;
    }
    const out = dispatch(state, tokens);
    for (const line of out) {
      console.log(line);
    }
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  run(text);
  return 0;
}

main();

module.exports = { run, dispatch, renderStat, renderTop, renderRange, main };
