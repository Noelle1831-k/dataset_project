"use strict";

function computeStats(board) {
  const active = board.activeListings();
  const prices = [];
  let totalQty = 0;
  let totalValue = 0;
  for (const listing of active) {
    prices.push(listing.price);
    totalQty += listing.qty;
    totalValue += listing.price * listing.qty;
  }
  prices.sort((left, right) => left - right);
  let avgPrice = 0;
  if (prices.length > 0) {
    avgPrice = Math.floor(prices.reduce((sum, value) => sum + value, 0) /
      prices.length);
  }
  let medianPrice = 0;
  if (prices.length > 0) {
    medianPrice = prices[Math.floor((prices.length - 1) / 2)];
  }
  const owners = new Set();
  for (const listing of active) {
    owners.add(listing.owner);
  }
  return {
    listings: active.length,
    qty: totalQty,
    value: totalValue,
    avgPrice,
    medianPrice,
    sellers: owners.size,
    trades: board.tradeCount,
    volume: board.volume,
    players: board.players.size,
  };
}

function statsReport(board, args) {
  if (args.length !== 0) {
    return "ERR ARG";
  }
  const stats = computeStats(board);
  return `STATS listings=${stats.listings} qty=${stats.qty} ` +
    `value=${stats.value} avg_price=${stats.avgPrice} ` +
    `median_price=${stats.medianPrice} sellers=${stats.sellers} ` +
    `trades=${stats.trades} volume=${stats.volume} players=${stats.players}`;
}

module.exports = { computeStats, statsReport };
