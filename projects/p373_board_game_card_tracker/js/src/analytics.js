"use strict";

const { CONDS, allCards, cardValue } = require("./store");
const { historyDepth } = require("./history");

function medianQuantity(cards) {
  if (!cards.length) {
    return 0;
  }
  const values = cards.map((card) => card.qty).sort((a, b) => a - b);
  const middle = Math.floor(values.length / 2);
  if (values.length % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function topFolder(cards) {
  const totals = {};
  for (const card of cards) {
    totals[card.folder] = (totals[card.folder] || 0) + card.qty;
  }
  const names = Object.keys(totals);
  if (!names.length) {
    return { folder: "-", qty: 0 };
  }
  names.sort((left, right) => {
    if (totals[right] !== totals[left]) {
      return totals[right] - totals[left];
    }
    return left < right ? -1 : 1;
  });
  return { folder: names[0], qty: totals[names[0]] };
}

function computeStats(state) {
  const cards = allCards(state);
  const qty = cards.reduce((total, card) => total + card.qty, 0);
  const value = cards.reduce((total, card) => total + cardValue(card), 0);
  const available = cards.filter((card) => card.qty >= 2).length;
  const top = topFolder(cards);
  const tags = new Set();
  const counts = {};
  for (const cond of CONDS) {
    counts[cond] = 0;
  }
  for (const card of cards) {
    for (const tag of card.tags) {
      tags.add(tag);
    }
    counts[card.cond] += 1;
  }
  return {
    cards: cards.length,
    qty,
    value,
    available,
    avgValue: cards.length ? Math.floor(value / cards.length) : 0,
    medianQty: medianQuantity(cards),
    folder: top.folder,
    folderQty: top.qty,
    tags: tags.size,
    undo: historyDepth(state),
    counts,
  };
}

function formatStats(stats) {
  const first = "STATS cards=" + stats.cards + " qty=" + stats.qty
    + " value=" + stats.value + " available=" + stats.available
    + " avg_value=" + stats.avgValue + " median_qty=" + stats.medianQty
    + " top_folder=" + stats.folder + ":" + stats.folderQty
    + " tags=" + stats.tags + " undo=" + stats.undo;
  const second = "COND " + CONDS.map((cond) => cond + "=" + stats.counts[cond]).join(" ");
  return [first, second];
}

module.exports = {
  medianQuantity,
  topFolder,
  computeStats,
  formatStats,
};
