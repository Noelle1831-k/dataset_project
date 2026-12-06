"use strict";
// Deterministic integer trending score and top-K ranking.

const { divTrunc } = require("./parser");

function scoreOf(article, clock) {
  let age = clock - article.createdAt;
  if (age < 0) {
    age = 0;
  }
  let fresh = 5000 - age * 7;
  if (fresh < 0) {
    fresh = 0;
  }
  const engage = article.views * 100 + article.reactions * 50;
  let quality = 1000 + divTrunc(article.sentiment, 10);
  if (quality < 0) {
    quality = 0;
  }
  return Math.floor((engage * quality) / 1000) + fresh;
}

function compareRanked(store, left, right) {
  const a = scoreOf(left, store.clock);
  const b = scoreOf(right, store.clock);
  if (a !== b) {
    return b - a;
  }
  if (left.ident < right.ident) {
    return -1;
  }
  if (left.ident > right.ident) {
    return 1;
  }
  return 0;
}

function ranked(store) {
  return store.values().sort((left, right) => compareRanked(store, left, right));
}

function topK(store, k) {
  const ordered = ranked(store);
  if (k < ordered.length) {
    return ordered.slice(0, k);
  }
  return ordered;
}

module.exports = { scoreOf, ranked, topK };
