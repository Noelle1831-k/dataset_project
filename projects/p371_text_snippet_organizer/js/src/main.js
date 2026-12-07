"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function dispatch(st, hist, cmd, args) {
  if (cmd === "ADD") {
    return mutations.opAdd(st, hist, args);
  }
  if (cmd === "UPD") {
    return mutations.opUpd(st, hist, args);
  }
  if (cmd === "RETAG") {
    return mutations.opRetag(st, hist, args);
  }
  if (cmd === "DEL") {
    return mutations.opDel(st, hist, args);
  }
  if (cmd === "UNDO") {
    return history.opUndo(st, hist);
  }
  if (cmd === "GET") {
    return query.opGet(st, args);
  }
  if (cmd === "TOP") {
    return ranking.opTop(st, args);
  }
  if (cmd === "SEARCH") {
    return query.opSearch(st, args);
  }
  if (cmd === "STATS") {
    return analytics.opStats(st, args);
  }
  if (cmd === "WRAP") {
    return analytics.opWrap(st, args);
  }
  return ["ERR UNKNOWN"];
}

function run(lines) {
  const st = store.makeStore();
  const hist = [];
  const rows = [];
  for (const raw of lines) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    const tokens = parser.tokenize(line);
    const cmd = tokens[0];
    const args = tokens.slice(1);
    if (cmd === "QUIT") {
      break;
    }
    const produced = dispatch(st, hist, cmd, args);
    for (const row of produced) {
      rows.push(row);
    }
  }
  return rows;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const rows = run(data.split(/\r?\n/));
  for (const row of rows) {
    process.stdout.write(row + "\n");
  }
}

main();
