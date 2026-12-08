"use strict";

const { LexError } = require("./lexer");

function createRegistry() {
  const cards = new Map();
  const folderIndex = new Map();
  const tagIndex = new Map();

  function indexCard(card) {
    if (!folderIndex.has(card.folder)) folderIndex.set(card.folder, new Set());
    if (!tagIndex.has(card.tag)) tagIndex.set(card.tag, new Set());
    folderIndex.get(card.folder).add(card.cardId);
    tagIndex.get(card.tag).add(card.cardId);
  }

  function unindexCard(card) {
    const folders = folderIndex.get(card.folder);
    const tags = tagIndex.get(card.tag);
    if (folders) folders.delete(card.cardId);
    if (tags) tags.delete(card.cardId);
  }

  function add(card) {
    if (cards.has(card.cardId)) {
      throw new LexError("DUP");
    }
    cards.set(card.cardId, card);
    indexCard(card);
  }

  function requireCard(cardId) {
    if (!cards.has(cardId)) {
      throw new LexError("NOTFOUND");
    }
    return cards.get(cardId);
  }

  function replace(card) {
    const old = requireCard(card.cardId);
    unindexCard(old);
    cards.set(card.cardId, card);
    indexCard(card);
  }

  function remove(cardId) {
    const card = requireCard(cardId);
    unindexCard(card);
    cards.delete(cardId);
    return card;
  }

  function allCards() {
    return [...cards.keys()].sort().map((key) => cards.get(key));
  }

  function conditionCounts() {
    const counts = {};
    for (const card of cards.values()) {
      counts[card.condition] = (counts[card.condition] || 0) + 1;
    }
    return counts;
  }

  function totals() {
    let units = 0;
    let value = 0;
    let score = 0;
    for (const card of cards.values()) {
      units += card.qty;
      value += card.qty * card.value;
      score += Math.floor((card.qty * card.value * ({ MINT: 1000, NEAR_MINT: 850, EXCELLENT: 700, GOOD: 450, PLAYED: 200 })[card.condition]) / 1000);
    }
    return { cards: cards.size, units, value, score };
  }

  return { add, requireCard, replace, remove, allCards, conditionCounts, totals };
}

module.exports = { createRegistry };
