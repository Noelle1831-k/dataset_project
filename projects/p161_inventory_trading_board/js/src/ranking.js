"use strict";

const { bounded, compareIds } = require("./parser");

function rankCompare(left, right) {
  if (left.revenue !== right.revenue) {
    return right.revenue - left.revenue;
  }
  const leftAvg = left.avgX100();
  const rightAvg = right.avgX100();
  if (leftAvg !== rightAvg) {
    return rightAvg - leftAvg;
  }
  if (left.trades !== right.trades) {
    return right.trades - left.trades;
  }
  return compareIds(left.pid, right.pid);
}

function rankSellers(board, args) {
  if (args.length !== 1) {
    return "ERR ARG";
  }
  const limit = bounded(args[0], 0, 1000000000);
  if (limit === null) {
    return "ERR ARG";
  }
  const sellers = [];
  for (const player of board.players.values()) {
    if (player.revenue > 0) {
      sellers.push(player);
    }
  }
  sellers.sort(rankCompare);
  const shown = Math.min(limit, sellers.length);
  const lines = [`RANK ${shown}`];
  let pos = 0;
  while (pos < shown) {
    const player = sellers[pos];
    lines.push(`${pos + 1} ${player.pid} ${player.revenue} ` +
      `${player.trades} ${player.avgX100()}`);
    pos += 1;
  }
  return lines.join("\n");
}

module.exports = { rankCompare, rankSellers };
