"use strict";

const { LexError } = require("./lexer");
const { COND_WEIGHTS, normalizeCondition, cardLine } = require("./domain");

function matches(card, query) {
  if (query.id !== undefined && card.cardId !== query.id) return false;
  if (query.name !== undefined && card.name !== query.name) return false;
  if (query.folder !== undefined && card.folder !== query.folder) return false;
  if (query.tag !== undefined && card.tag !== query.tag) return false;
  if (query.cond !== undefined && card.condition !== normalizeCondition(query.cond)) return false;
  if (card.qty < Number(query.minqty ?? "1")) return false;
  if (card.qty > Number(query.maxqty ?? "999")) return false;
  if (card.value < Number(query.minvalue ?? "0")) return false;
  if (card.value > Number(query.maxvalue ?? "9999")) return false;
  return true;
}

function sortValue(card, key) {
  if (key === "name") return card.name;
  if (key === "value") return card.value;
  if (key === "qty") return card.qty;
  if (key === "cond") return COND_WEIGHTS[card.condition];
  if (key === "score") {
    return Math.floor((card.qty * card.value * COND_WEIGHTS[card.condition]) / 1000);
  }
  return card.cardId;
}

function comparePrimary(left, right, key, descending) {
  const a = sortValue(left, key);
  const b = sortValue(right, key);
  if (a < b) return descending ? 1 : -1;
  if (a > b) return descending ? -1 : 1;
  return 0;
}

function searchCards(repository, query) {
  const key = query.sort ?? "id";
  if (!["id", "name", "value", "qty", "cond", "score"].includes(key)) {
    throw new LexError("ARG");
  }
  const order = query.order ?? "asc";
  if (!["asc", "desc"].includes(order)) {
    throw new LexError("ARG");
  }
  let hits = repository.allCards().filter((card) => matches(card, query));
  hits.sort((a, b) => (a.cardId < b.cardId ? -1 : a.cardId > b.cardId ? 1 : 0));
  hits.sort((a, b) => comparePrimary(a, b, key, order === "desc"));
  const limit = Number(query.limit ?? "100");
  hits = hits.slice(0, limit);
  return [`SEARCH count=${hits.length}`, ...hits.map(cardLine)];
}

module.exports = { matches, sortValue, searchCards };
