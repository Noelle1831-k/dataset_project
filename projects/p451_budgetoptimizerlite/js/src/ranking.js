"use strict";

const parser = require("./parser");

const MAX_TOPN = 64;

function scoreOf(e) {
  let base = e.amount;
  if (e.kind === "expense") {
    base = e.amount + e.goal;
  }
  return base * 100 + e.prio;
}

function candidates(entries, selector) {
  const out = [];
  for (const e of entries) {
    if (selector === "ALL" || e.kind === selector) {
      out.push(e);
    }
  }
  return out;
}

function rankRows(entries, selector, topn) {
  const pool = candidates(entries, selector);
  pool.sort((a, b) => {
    const sa = scoreOf(a);
    const sb = scoreOf(b);
    if (sa !== sb) {
      return sb - sa;
    }
    if (a.eid < b.eid) {
      return -1;
    }
    if (a.eid > b.eid) {
      return 1;
    }
    return 0;
  });
  if (pool.length > topn) {
    pool.length = topn;
  }
  return pool;
}

function formatRows(rows) {
  const lines = [];
  let pos = 1;
  for (const e of rows) {
    lines.push("RANK " + pos + " " + e.eid + " " + e.kind + " " + e.amount + " " +
      e.cat + " " + e.goal + " " + e.prio + " " + scoreOf(e));
    pos += 1;
  }
  return lines;
}

function rank(st, tokens) {
  if (tokens.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const [selector, code] = parser.parseSelector(tokens[1]);
  if (code !== null) {
    return ["ERR " + code];
  }
  const [topn, countCode] = parser.parseCount(tokens[2], MAX_TOPN);
  if (countCode !== null) {
    return ["ERR " + countCode];
  }
  const entries = [];
  for (const eid of st.idsSorted()) {
    entries.push(st.find(eid));
  }
  const rows = rankRows(entries, selector, topn);
  const lines = formatRows(rows);
  lines.push("RANKED " + rows.length + " " + entries.length);
  return lines;
}

module.exports = { MAX_TOPN, scoreOf, candidates, rankRows, formatRows, rank };
