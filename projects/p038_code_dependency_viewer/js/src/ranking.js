"use strict";

const query = require("./query");

function rankRows(st) {
  const rows = [];
  const ids = st.ids();
  for (let i = 0; i < ids.length; i += 1) {
    const m = st.get(ids[i]);
    rows.push({
      id: ids[i],
      lines: m.lines,
      impact: query.impact(st, ids[i]).length,
    });
  }
  rows.sort(function (r1, r2) {
    if (r1.impact !== r2.impact) {
      return r2.impact - r1.impact;
    }
    if (r1.lines !== r2.lines) {
      return r2.lines - r1.lines;
    }
    if (r1.id < r2.id) {
      return -1;
    }
    if (r1.id > r2.id) {
      return 1;
    }
    return 0;
  });
  return rows;
}

function top(st, k) {
  let rows = rankRows(st);
  if (k < rows.length) {
    rows = rows.slice(0, k);
  }
  return rows;
}

function formatTop(rows) {
  const out = ["TOP " + String(rows.length)];
  let rank = 1;
  for (let i = 0; i < rows.length; i += 1) {
    const r = rows[i];
    out.push(String(rank) + " " + r.id + " " + String(r.impact) + " " + String(r.lines));
    rank += 1;
  }
  return out;
}

module.exports = { rankRows, top, formatTop };
