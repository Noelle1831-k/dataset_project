"use strict";

const parser = require("./parser");
const ranking = require("./ranking");

function emptyReport() {
  return [
    "TOTAL 0",
    "ACTIVE 0",
    "RESOLVED 0",
    "LOGS 0",
    "SEV_SUM 0",
    "SEV_MAX 0",
    "SEV_MIN 0",
    "SEV_MEAN 0",
    "DUR_SUM 0",
    "DUR_MEAN 0",
    "TOP - -"
  ];
}

function stats(store, history, tokens) {
  if (tokens.length > 2) {
    return { ok: false, lines: ["ERR ARGS"] };
  }
  let mode = "ALL";
  if (tokens.length === 2) {
    mode = parser.parseFilter(tokens[1]);
    if (mode === null) {
      return { ok: false, lines: ["ERR FILTER"] };
    }
  }
  const rows = store.selected(mode);
  if (rows.length === 0) {
    return { ok: true, lines: emptyReport() };
  }
  let total = rows.length;
  let active = 0;
  let resolved = 0;
  let logs = 0;
  let sevSum = 0;
  let sevMax = 0;
  let sevMin = 10;
  let durSum = 0;
  for (let i = 0; i < rows.length; i += 1) {
    const cond = rows[i];
    if (cond.status === "ACTIVE") {
      active += 1;
    } else {
      resolved += 1;
    }
    logs += cond.logCount();
    sevSum += cond.severity;
    durSum += cond.duration;
    if (cond.severity > sevMax) {
      sevMax = cond.severity;
    }
    if (cond.severity < sevMin) {
      sevMin = cond.severity;
    }
  }
  const sevMean = Math.floor(sevSum / total);
  const durMean = Math.floor(durSum / total);
  const top = ranking.bestCondition(rows);
  const lines = [
    "TOTAL " + total,
    "ACTIVE " + active,
    "RESOLVED " + resolved,
    "LOGS " + logs,
    "SEV_SUM " + sevSum,
    "SEV_MAX " + sevMax,
    "SEV_MIN " + sevMin,
    "SEV_MEAN " + sevMean,
    "DUR_SUM " + durSum,
    "DUR_MEAN " + durMean,
    "TOP " + top.id + " " + top.name
  ];
  return { ok: true, lines };
}

module.exports = { stats, emptyReport };
