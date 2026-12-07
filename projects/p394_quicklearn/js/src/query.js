"use strict";

function matchesCategory(card, category) {
  if (category === null || category === undefined || category === "*") {
    return true;
  }
  return card.category === category;
}

function matchesScore(card, minScore) {
  if (minScore === null || minScore === undefined) {
    return true;
  }
  return card.score >= minScore;
}

function select(store, category, minScore) {
  const picked = [];
  for (const card of store.cards) {
    if (!matchesCategory(card, category)) {
      continue;
    }
    if (!matchesScore(card, minScore)) {
      continue;
    }
    picked.push(card);
  }
  return picked;
}

function distinctCategories(store) {
  const seen = {};
  for (const card of store.cards) {
    seen[card.category] = true;
  }
  const names = Object.keys(seen);
  names.sort();
  return names;
}

function cardsInCategory(store, category) {
  return select(store, category, 0);
}

module.exports = {
  matchesCategory,
  matchesScore,
  select,
  distinctCategories,
  cardsInCategory
};
