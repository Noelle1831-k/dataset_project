"use strict";

const parser = require("./parser");

function formatRow(cond) {
  return [
    cond.id,
    cond.name,
    cond.severity,
    cond.duration,
    cond.status,
    cond.logCount()
  ].join(" ");
}

function listConditions(store, history, tokens) {
  if (tokens.length > 2) {
    return { ok: false, lines: ["ERR ARGS"] };
  }
  let mode = "ACTIVE";
  if (tokens.length === 2) {
    mode = parser.parseFilter(tokens[1]);
    if (mode === null) {
      return { ok: false, lines: ["ERR ARGS"] };
    }
  }
  const rows = store.selected(mode);
  const lines = [];
  for (let i = 0; i < rows.length; i += 1) {
    lines.push(formatRow(rows[i]));
  }
  lines.push("COUNT " + rows.length);
  return { ok: true, lines };
}

function trend(store, history, tokens) {
  if (tokens.length < 2 || tokens.length > 3) {
    return { ok: false, lines: ["ERR ARGS"] };
  }
  const cid = parser.parsePositive(tokens[1]);
  if (cid === null) {
    return { ok: false, lines: ["ERR ID"] };
  }
  const cond = store.get(cid);
  if (cond === undefined) {
    return { ok: false, lines: ["ERR ID"] };
  }
  let window = 10;
  if (tokens.length === 3) {
    window = parser.parseStrictInt(tokens[2], 1, 100);
    if (window === null) {
      return { ok: false, lines: ["ERR RANGE"] };
    }
  }
  const logs = cond.logs;
  let start = 0;
  if (logs.length > window) {
    start = logs.length - window;
  }
  const series = [];
  let idx = start;
  while (idx < logs.length) {
    series.push(logs[idx][0]);
    idx += 1;
  }
  const lines = [];
  let pos = 1;
  for (let i = 0; i < series.length; i += 1) {
    lines.push(pos + " " + series[i]);
    pos += 1;
  }
  let delta = 0;
  let direction = "flat";
  if (series.length >= 1) {
    delta = series[series.length - 1] - series[0];
    if (delta > 0) {
      direction = "up";
    } else if (delta < 0) {
      direction = "down";
    }
  }
  lines.push("DELTA " + delta);
  lines.push("DIR " + direction);
  return { ok: true, lines };
}

module.exports = { listConditions, trend, formatRow };
