"use strict";

const parser = require("./parser");

function compareRank(a, b) {
  if (a.score !== b.score) {
    return b.score - a.score;
  }
  if (a.kills !== b.kills) {
    return b.kills - a.kills;
  }
  if (a.id < b.id) {
    return -1;
  }
  if (a.id > b.id) {
    return 1;
  }
  return 0;
}

function ordered(state) {
  const rows = state.snipers.slice();
  rows.sort(compareRank);
  return rows;
}

function leader(state) {
  const rows = ordered(state);
  if (rows.length === 0) {
    return "NONE";
  }
  return rows[0].id;
}

function queryRank(state, toks) {
  if (toks.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const limit = parser.parseRange(toks[2], 0, 24);
  if (!limit.ok) {
    return ["ERR DOMAIN"];
  }
  const rows = ordered(state);
  if (limit.value === 0 || rows.length === 0) {
    return ["RANK EMPTY"];
  }
  const out = [];
  let position = 1;
  while (position <= limit.value && position <= rows.length) {
    const rec = rows[position - 1];
    out.push("RANK " + position + " " + rec.id + " " + rec.score + " " + rec.kills);
    position += 1;
  }
  return out;
}

module.exports = { compareRank, ordered, leader, queryRank };
