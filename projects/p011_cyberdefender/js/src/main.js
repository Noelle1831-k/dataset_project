"use strict";

const fs = require("fs");
const parser = require("./parser");
const history = require("./history");
const query = require("./query");
const mutations = require("./mutations");
const ranking = require("./ranking");
const analytics = require("./analytics");
const { Store } = require("./store");

function doRank(store, parts) {
  if (parts.length !== 2) {
    return "ERR SYNTAX";
  }
  const minSev = parser.parseRange(parts[1], 1, 5);
  if (minSev === null) {
    return "ERR ARG";
  }
  const rows = ranking.rankRows(query.collect(store), minSev);
  const lines = [`RANK ${minSev} ${rows.length}`];
  for (const row of rows) {
    lines.push(`${row.eid}:${analytics.fmtHundredths(row.score)}`);
  }
  return lines.join("\n");
}

function doScore(store, parts) {
  if (parts.length !== 2) {
    return "ERR SYNTAX";
  }
  const ev = store.get(parts[1]);
  if (ev === undefined) {
    return "ERR NOENT";
  }
  const counts = analytics.srcCounts(query.collect(store));
  const score = analytics.riskHundredths(ev, counts);
  return `SCORE ${ev.eid} ${analytics.fmtHundredths(score)} ${analytics.levelOf(score)}`;
}

function doStats(store, parts) {
  if (parts.length !== 1) {
    return "ERR SYNTAX";
  }
  const stats = analytics.aggregate(query.collect(store));
  return `STATS n=${stats.n} avg=${analytics.fmtHundredths(stats.avg)} max=${analytics.fmtHundredths(stats.high)} min=${analytics.fmtHundredths(stats.low)} src=${stats.uniq}`;
}

function run(store, line) {
  const parts = parser.tokenize(line);
  if (parts.length === 0) {
    return null;
  }
  const cmd = parts[0];
  if (cmd === "ADD") {
    return mutations.doAdd(store, parts);
  }
  if (cmd === "DEL") {
    return mutations.doDel(store, parts);
  }
  if (cmd === "UPDATE") {
    return mutations.doUpdate(store, parts);
  }
  if (cmd === "TAG") {
    return mutations.doTag(store, parts);
  }
  if (cmd === "RANK") {
    return doRank(store, parts);
  }
  if (cmd === "SCORE") {
    return doScore(store, parts);
  }
  if (cmd === "BATCH") {
    return mutations.doBatch(store, parts);
  }
  if (cmd === "UNDO") {
    if (parts.length !== 1) {
      return "ERR SYNTAX";
    }
    if (!history.hasHistory(store)) {
      return "ERR EMPTY";
    }
    return `OK ${history.restore(store)}`;
  }
  if (cmd === "STATS") {
    return doStats(store, parts);
  }
  return "ERR SYNTAX";
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const store = new Store();
  const out = [];
  for (const raw of input.split("\n")) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    if (line === "QUIT") {
      break;
    }
    const result = run(store, line);
    if (result !== null) {
      out.push(result);
    }
  }
  if (out.length > 0) {
    process.stdout.write(`${out.join("\n")}\n`);
  }
}

main();
