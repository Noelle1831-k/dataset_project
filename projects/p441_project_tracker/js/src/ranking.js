"use strict";

const parser = require("./parser");
const store = require("./store");

const ACT_CAP = 999999;

function compareRank(a, b) {
  if (a.pri !== b.pri) {
    return b.pri - a.pri;
  }
  if (a.act !== b.act) {
    return b.act - a.act;
  }
  if (a.est !== b.est) {
    return a.est - b.est;
  }
  if (a.id < b.id) {
    return -1;
  }
  if (a.id > b.id) {
    return 1;
  }
  return 0;
}

function rankKey(task) {
  return [-task.pri, -task.act, task.est, task.id];
}

function scoreOf(task) {
  let act = task.act;
  if (act > ACT_CAP) {
    act = ACT_CAP;
  }
  return task.pri * 1000000 + act;
}

function topK(project, k) {
  const pool = [];
  let idx = 0;
  while (idx < store.tasks.length) {
    const task = store.tasks[idx];
    if (task.project === project) {
      pool.push(task);
    }
    idx += 1;
  }
  pool.sort(compareRank);
  let limit = k;
  if (limit > pool.length) {
    limit = pool.length;
  }
  const picked = [];
  let pos = 0;
  while (pos < limit) {
    const task = pool[pos];
    picked.push([pos + 1, task.id, scoreOf(task)]);
    pos += 1;
  }
  return [picked, pool.length];
}

function cmdRank(toks) {
  if (toks.length !== 3) {
    return "ERR ARG";
  }
  const project = toks[1];
  if (!parser.validProject(project)) {
    return "ERR ARG";
  }
  const k = parser.parseRange(toks[2], 1, 1000);
  if (k === null) {
    return "ERR RANGE";
  }
  if (!store.projectExists(project)) {
    return "ERR NOTFOUND";
  }
  const result = topK(project, k);
  const floor = result[1];
  const lines = [];
  for (let i = 0; i < result[0].length; i += 1) {
    const row = result[0][i];
    lines.push("R" + row[0] + " " + row[1] + " " + row[2]);
  }
  lines.push("END " + floor);
  return lines.join("\n");
}

module.exports = {
  compareRank,
  rankKey,
  scoreOf,
  topK,
  cmdRank,
};
