"use strict";

// Basis-point rollups and canonical stdout line formatters.
function ratingBps(total, count) {
  if (!count || count <= 0) {
    return 0;
  }
  return Math.floor((total * 10000) / count);
}

function renderFilter(rows, total) {
  const lines = ["OK FILTER count=" + rows.length + " total=" + total];
  rows.forEach((row) => {
    const item = row.listing;
    lines.push("ROW lid=" + item.id + " item=" + item.item + " seller=" +
      item.seller + " price=" + item.price + " qty=" + item.qty +
      " rating=" + row.rating);
  });
  return lines;
}

function renderTrade(lid, qty, cost, fee, net, balance, left) {
  return "OK TRADE lid=" + lid + " qty=" + qty + " cost=" + cost +
    " fee=" + fee + " net=" + net + " buyer_balance=" + balance +
    " left=" + left;
}

function renderRemove(lid, qty) {
  return "OK REMOVE lid=" + lid + " qty=" + qty;
}

function renderRate(pid, score, count, meanBps) {
  return "OK RATE pid=" + pid + " score=" + score + " count=" + count +
    " mean_bps=" + meanBps;
}

module.exports = {
  ratingBps, renderFilter, renderTrade, renderRemove, renderRate,
};
