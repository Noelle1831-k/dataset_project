"use strict";

const analytics = require("./analytics");
const parser = require("./parser");

function compareRows(left, right) {
  if (left.rating !== right.rating) {
    return left.rating > right.rating;
  }
  if (left.goals !== right.goals) {
    return left.goals > right.goals;
  }
  if (left.meanPoss !== right.meanPoss) {
    return left.meanPoss > right.meanPoss;
  }
  return left.tid < right.tid;
}

function insertRow(rows, row) {
  let cursor = 0;
  while (cursor < rows.length && !compareRows(row, rows[cursor])) {
    cursor += 1;
  }
  rows.splice(cursor, 0, row);
}

function buildRows(st) {
  const rows = [];
  for (let i = 0; i < st.teams.length; i += 1) {
    const team = st.teams[i];
    if (!team.active) {
      continue;
    }
    const agg = analytics.aggregate(st, team.tid);
    rows.push({
      tid: team.tid,
      rating: agg.rating,
      goals: agg.goals,
      meanPoss: agg.meanPoss,
    });
  }
  return rows;
}

function rankTeams(st, limit) {
  const rows = buildRows(st);
  const ordered = [];
  for (let i = 0; i < rows.length; i += 1) {
    insertRow(ordered, rows[i]);
  }
  let take = limit;
  if (take > ordered.length) {
    take = ordered.length;
  }
  if (take <= 0) {
    return ["OK RANK EMPTY"];
  }
  const lines = [];
  for (let i = 0; i < take; i += 1) {
    const row = ordered[i];
    lines.push("RANK " + String(i + 1) + " " + row.tid + " " + String(row.rating));
  }
  return lines;
}

function cmdRank(st, args) {
  if (args.length !== 1) {
    return ["ERR USAGE"];
  }
  const parsed = parser.parseIntStrict(args[0]);
  if (!parsed.ok) {
    return ["ERR BAD_ARG"];
  }
  if (parsed.value < 1 || parsed.value > 1000) {
    return ["ERR BAD_ARG"];
  }
  return rankTeams(st, parsed.value);
}

module.exports = { buildRows, cmdRank, compareRows, insertRow, rankTeams };
