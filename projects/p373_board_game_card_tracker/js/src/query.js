"use strict";

const { SCORES, cardsById, cardValue, tagsText } = require("./store");

function matches(card, folder, tag, minimum, minQty) {
  if (folder !== null && card.folder !== folder) {
    return false;
  }
  if (tag !== null && !card.tags.includes(tag)) {
    return false;
  }
  if (minimum !== null && SCORES[card.cond] < SCORES[minimum]) {
    return false;
  }
  if (card.qty < minQty) {
    return false;
  }
  return true;
}

function searchCards(state, folder, tag, minimum, minQty) {
  const rows = [];
  for (const card of cardsById(state)) {
    if (!matches(card, folder, tag, minimum, minQty)) {
      continue;
    }
    rows.push(card);
  }
  return rows;
}

function formatCard(card) {
  return "CARD " + card.id + " " + card.name + " " + card.qty + " "
    + card.cond + " " + card.folder + " " + tagsText(card) + " "
    + cardValue(card);
}

function availableCards(state) {
  return cardsById(state).filter((card) => card.qty >= 2);
}

module.exports = {
  matches,
  searchCards,
  formatCard,
  availableCards,
};
