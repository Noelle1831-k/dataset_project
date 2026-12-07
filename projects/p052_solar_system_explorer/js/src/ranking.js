"use strict";

const analytics = require("./analytics");
const parser = require("./parser");

function rankedShips(fleet) {
  const ships = fleet.ships.slice();
  ships.sort(function (left, right) {
    const leftScore = analytics.shipScore(left);
    const rightScore = analytics.shipScore(right);
    if (leftScore !== rightScore) {
      return rightScore - leftScore;
    }
    if (left.id < right.id) {
      return -1;
    }
    return left.id > right.id ? 1 : 0;
  });
  return ships;
}

function opRank(fleet, args) {
  if (args.length !== 1) {
    return "ERR SYNTAX";
  }
  const limit = parser.parseRange(args[0], 1, 20);
  if (limit === null) {
    return "ERR ARG";
  }
  const ships = rankedShips(fleet);
  const shown = Math.min(limit, ships.length);
  const lines = [];
  let i = 0;
  while (i < shown) {
    const ship = ships[i];
    lines.push("RANK " + (i + 1) + " " + ship.id + " " + analytics.shipScore(ship));
    i += 1;
  }
  lines.push("RANKED " + shown + " total=" + ships.length);
  return lines.join("\n");
}

module.exports = {
  rankedShips,
  opRank,
};
