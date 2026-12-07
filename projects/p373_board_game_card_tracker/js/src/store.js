"use strict";

const CAPACITY = 64;
const MAX_TAGS = 3;
const MAX_HISTORY = 128;
const CONDS = ["POOR", "PLAYED", "GOOD", "EXCELLENT", "NEAR_MINT", "MINT"];
const SCORES = {
  POOR: 10,
  PLAYED: 25,
  GOOD: 40,
  EXCELLENT: 60,
  NEAR_MINT: 80,
  MINT: 100,
};

function makeCard(id, name, qty, cond, folder, tags) {
  return { id, name, qty, cond, folder, tags: Array.from(tags) };
}

function cloneCard(card) {
  return makeCard(card.id, card.name, card.qty, card.cond, card.folder, card.tags);
}

function newState() {
  return { cards: new Map(), history: [] };
}

function cardValue(card) {
  return card.qty * SCORES[card.cond];
}

function getCard(state, id) {
  return state.cards.get(id);
}

function putCard(state, card) {
  if (!state.cards.has(card.id) && state.cards.size >= CAPACITY) {
    return false;
  }
  state.cards.set(card.id, card);
  return true;
}

function deleteCard(state, id) {
  return state.cards.delete(id);
}

function allCards(state) {
  return Array.from(state.cards.values());
}

function cardsById(state) {
  return allCards(state).sort((left, right) => left.id - right.id);
}

function tagsText(card) {
  return card.tags.length ? card.tags.slice().sort().join(",") : "-";
}

module.exports = {
  CAPACITY,
  MAX_TAGS,
  MAX_HISTORY,
  CONDS,
  SCORES,
  makeCard,
  cloneCard,
  newState,
  cardValue,
  getCard,
  putCard,
  deleteCard,
  allCards,
  cardsById,
  tagsText,
};
