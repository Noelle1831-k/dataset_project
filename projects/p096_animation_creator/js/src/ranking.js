"use strict";

const parser = require("./parser");
const analytics = require("./analytics");

function cmdRank(store, args) {
  if (args.length !== 1) {
    return "ERR ARG";
  }
  if (!parser.isDigitToken(args[0])) {
    return "ERR TYPE";
  }
  let limit = parser.parseRange(args[0], 1, 1000000);
  if (limit === null) {
    return "ERR RANGE";
  }
  const rows = [];
  for (const track of store.tracks) {
    rows.push({ id: track.id, motion: analytics.trackMotion(track) });
  }
  rows.sort((a, b) => {
    if (a.motion !== b.motion) {
      return b.motion - a.motion;
    }
    return a.id - b.id;
  });
  if (limit > rows.length) {
    limit = rows.length;
  }
  const lines = ["RANK " + limit];
  let i = 0;
  while (i < limit) {
    lines.push("R " + (i + 1) + " " + rows[i].id + " " + rows[i].motion);
    i += 1;
  }
  return lines.join("\n");
}

module.exports = { cmdRank };
