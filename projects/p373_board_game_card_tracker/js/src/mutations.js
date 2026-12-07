"use strict";

const {
  CAPACITY,
  MAX_TAGS,
  cardValue,
  cloneCard,
  deleteCard,
  getCard,
  makeCard,
  putCard,
} = require("./store");
const { fail } = require("./parser");
const { pushHistory } = require("./history");

function addCard(state, id, name, qty, cond, folder, tags) {
  if (state.cards.has(id)) {
    fail("DUPLICATE");
  }
  if (state.cards.size >= CAPACITY) {
    fail("CAPACITY");
  }
  const card = makeCard(id, name, qty, cond, folder, tags);
  putCard(state, card);
  pushHistory(state, "ADD", card, false);
  return cardValue(card);
}

function updateCard(state, id, field, value) {
  const card = getCard(state, id);
  if (!card) {
    fail("NOTFOUND");
  }
  const old = cloneCard(card);
  if (field === "TAG") {
    const tag = value.tag;
    if (value.sign === "+") {
      if (card.tags.includes(tag)) {
        fail("DUPLICATE");
      }
      if (card.tags.length >= MAX_TAGS) {
        fail("LIMIT");
      }
      card.tags.push(tag);
      card.tags.sort();
    } else {
      if (!card.tags.includes(tag)) {
        fail("NOTFOUND");
      }
      card.tags = card.tags.filter((item) => item !== tag);
    }
  } else if (field === "QTY") {
    card.qty = value;
  } else if (field === "COND") {
    card.cond = value;
  } else if (field === "FOLDER") {
    card.folder = value;
  } else if (field === "NAME") {
    card.name = value;
  } else {
    fail("DOMAIN");
  }
  pushHistory(state, "UPDATE", old, true);
  return card;
}

function removeCard(state, id) {
  const card = getCard(state, id);
  if (!card) {
    fail("NOTFOUND");
  }
  deleteCard(state, id);
  pushHistory(state, "REMOVE", card, true);
  return card;
}

module.exports = {
  addCard,
  updateCard,
  removeCard,
};
