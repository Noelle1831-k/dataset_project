"use strict";

const { SCORES, allCards, cardValue } = require("./store");

function sortKey(card, key) {
  const value = cardValue(card);
  const score = SCORES[card.cond];
  if (key === "VALUE") {
    return [-value, -card.qty, -score, card.id];
  }
  if (key === "QTY") {
    return [-card.qty, -value, card.id];
  }
  if (key === "COND") {
    return [-score, -value, card.id];
  }
  return [card.name, card.id];
}

function compareKeys(left, right) {
  for (let index = 0; index < left.length; index += 1) {
    if (left[index] < right[index]) {
      return -1;
    }
    if (left[index] > right[index]) {
      return 1;
    }
  }
  return 0;
}

function metricFor(card, key) {
  if (key === "VALUE") {
    return cardValue(card);
  }
  if (key === "QTY") {
    return card.qty;
  }
  if (key === "COND") {
    return SCORES[card.cond];
  }
  return card.name;
}

function rankCards(state, count, key) {
  const ranked = allCards(state);
  ranked.sort((left, right) => {
    return compareKeys(sortKey(left, key), sortKey(right, key));
  });
  return ranked.slice(0, count);
}

module.exports = {
  sortKey,
  compareKeys,
  metricFor,
  rankCards,
};
