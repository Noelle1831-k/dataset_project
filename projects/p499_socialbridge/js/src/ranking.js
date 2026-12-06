"use strict";

const parser = require("./parser");
const store = require("./store");

function professionalRows(state, limit) {
  const rows = [];
  for (const profile of state.profiles.values()) {
    if (profile.role !== "pro") {
      continue;
    }
    const accepted = store.acceptedForPro(state, profile.id);
    rows.push({ id: profile.id, accepted, score: profile.score });
  }
  rows.sort((left, right) => {
    if (left.accepted !== right.accepted) {
      return right.accepted - left.accepted;
    }
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    return parser.compareIdent(left.id, right.id);
  });
  if (rows.length > limit) {
    return rows.slice(0, limit);
  }
  return rows;
}

function renderRanking(state, limit) {
  const rows = professionalRows(state, limit);
  const lines = ["RANKING " + String(rows.length)];
  for (const row of rows) {
    lines.push(row.id + " " + String(row.accepted) + " " + String(row.score));
  }
  return lines.join("\n");
}

function runRank(state, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const limit = parser.inRange(args[0], 1, 20);
  if (limit === null) {
    return "ERR ARGS";
  }
  return renderRanking(state, limit);
}

module.exports = {
  professionalRows,
  renderRanking,
  runRank,
};
