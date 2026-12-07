"use strict";

const parser = require("./parser");
const query = require("./query");
const store = require("./store");

function medianEstimate(rows) {
  if (rows.length === 0) {
    return 0;
  }
  const values = rows.map((task) => task.est).sort((a, b) => a - b);
  const n = values.length;
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return values[mid];
  }
  return Math.floor((values[mid - 1] + values[mid]) / 2);
}

function summarize(project) {
  const rows = query.select(project, null, null);
  const n = rows.length;
  let done = 0;
  let est = 0;
  let act = 0;
  let pri = 0;
  let over = 0;
  for (let i = 0; i < rows.length; i += 1) {
    const task = rows[i];
    if (task.status === "DONE") {
      done += 1;
    }
    est += task.est;
    act += task.act;
    pri += task.pri;
    if (task.act > task.est) {
      over += 1;
    }
  }
  let avgpri = 0;
  if (n > 0) {
    avgpri = Math.floor(pri / n);
  }
  let effbp = 0;
  if (est > 0) {
    effbp = Math.floor((act * 10000) / est);
  }
  return {
    n: n,
    done: done,
    open: n - done,
    est: est,
    act: act,
    avgpri: avgpri,
    medest: medianEstimate(rows),
    over: over,
    effbp: effbp,
  };
}

function formatStats(project, s) {
  const parts = [
    "STATS",
    project,
    "n=" + s.n,
    "done=" + s.done,
    "open=" + s.open,
    "est=" + s.est,
    "act=" + s.act,
    "avgpri=" + s.avgpri,
    "medest=" + s.medest,
    "over=" + s.over,
    "effbp=" + s.effbp,
  ];
  return parts.join(" ");
}

function cmdStats(toks) {
  if (toks.length !== 2) {
    return "ERR ARG";
  }
  const project = toks[1];
  if (!parser.validProject(project)) {
    return "ERR ARG";
  }
  if (!store.projectExists(project)) {
    return "ERR NOTFOUND";
  }
  const s = summarize(project);
  return formatStats(project, s);
}

module.exports = {
  medianEstimate,
  summarize,
  formatStats,
  cmdStats,
};
