"use strict";

const query = require("./query");

const K_LIMIT = 3000;

function rankCompare(a, b) {
  if (a.score !== b.score) {
    return b.score - a.score;
  }
  if (a.minutes !== b.minutes) {
    return a.minutes - b.minutes;
  }
  if (a.cid < b.cid) {
    return -1;
  }
  if (a.cid > b.cid) {
    return 1;
  }
  return 0;
}

function densityCompare(a, b) {
  const da = a.density();
  const db = b.density();
  if (da !== db) {
    return db - da;
  }
  if (a.score !== b.score) {
    return b.score - a.score;
  }
  if (a.minutes !== b.minutes) {
    return a.minutes - b.minutes;
  }
  if (a.cid < b.cid) {
    return -1;
  }
  if (a.cid > b.cid) {
    return 1;
  }
  return 0;
}

function rankCards(cards) {
  return cards.slice().sort(rankCompare);
}

function topCards(store, k, category, minScore) {
  const picked = query.select(store, category, minScore);
  const ordered = rankCards(picked);
  if (k > ordered.length) {
    k = ordered.length;
  }
  return ordered.slice(0, k);
}

function buildPlan(store, budget) {
  const candidates = query.select(store, "*", 0);
  const ordered = candidates.slice().sort(densityCompare);
  const picks = [];
  let used = 0;
  let total = 0;
  for (const card of ordered) {
    if (card.minutes > budget - used) {
      continue;
    }
    used += card.minutes;
    total += card.score;
    picks.push(card);
  }
  return { picks, used, total };
}

module.exports = { K_LIMIT, rankCards, topCards, buildPlan, densityCompare };
