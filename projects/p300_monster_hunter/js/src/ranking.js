"use strict";

const parser = require("./parser");
const query = require("./query");
const store = require("./store");

function bountyOf(mon) {
  return mon.reward + mon.threat * 100;
}

function rankRows(world, limit) {
  const rows = [];
  for (const mon of query.huntedRoster(world)) {
    rows.push({ id: mon.id, threat: mon.threat, bounty: bountyOf(mon) });
  }
  rows.sort((left, right) => {
    if (left.bounty !== right.bounty) {
      return right.bounty - left.bounty;
    }
    if (left.threat !== right.threat) {
      return right.threat - left.threat;
    }
    return left.id - right.id;
  });
  if (limit < rows.length) {
    return rows.slice(0, limit);
  }
  return rows;
}

function handleRank(world, tokens) {
  const args = parser.parseArgs(tokens, 1);
  if (args === null) {
    return parser.err("ARGS");
  }
  const limit = args[0];
  if (!parser.inRange(limit, 1, store.MAX_UNDO)) {
    return parser.err("RANGE");
  }

  const rows = rankRows(world, limit);
  const lines = ["TOP " + rows.length];
  for (let i = 0; i < rows.length; i += 1) {
    const row = rows[i];
    lines.push("R " + (i + 1) + " " + row.id + " " + row.bounty + " " + row.threat);
  }
  return lines;
}

module.exports = { bountyOf, rankRows, handleRank };
