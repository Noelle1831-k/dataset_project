"use strict";
// Predicate matching: category filters, keyword overlap and related stories.

const { scoreOf } = require("./ranking");

const PUNCT = ".,!?:;'\"()[]-";

function keywords(title) {
  const seen = new Set();
  const parts = title.split(" ");
  for (let i = 0; i < parts.length; i += 1) {
    const low = parts[i].toLowerCase();
    let clean = "";
    for (let j = 0; j < low.length; j += 1) {
      const ch = low[j];
      if (PUNCT.indexOf(ch) < 0) {
        clean += ch;
      }
    }
    if (clean.length >= 3) {
      seen.add(clean);
    }
  }
  return Array.from(seen).sort();
}

function jaccardBp(left, right) {
  if (left.length === 0 || right.length === 0) {
    return 0;
  }
  const rightSet = new Set(right);
  let inter = 0;
  for (let i = 0; i < left.length; i += 1) {
    if (rightSet.has(left[i])) {
      inter += 1;
    }
  }
  const union = left.length + right.length - inter;
  if (union <= 0) {
    return 0;
  }
  return Math.floor((inter * 1000) / union);
}

function comparePair(left, right) {
  if (left[0] !== right[0]) {
    return right[0] - left[0];
  }
  if (left[1] < right[1]) {
    return -1;
  }
  if (left[1] > right[1]) {
    return 1;
  }
  return 0;
}

function listArticles(store, category, minScore) {
  const picked = [];
  const all = store.values();
  for (let i = 0; i < all.length; i += 1) {
    const article = all[i];
    if (category !== "*" && article.category !== category) {
      continue;
    }
    const score = scoreOf(article, store.clock);
    if (score < minScore) {
      continue;
    }
    picked.push([score, article.ident]);
  }
  picked.sort(comparePair);
  return picked;
}

function relate(store, ident, limit) {
  const anchor = store.get(ident);
  if (anchor === null) {
    return [];
  }
  const base = keywords(anchor.title);
  const scored = [];
  const all = store.values();
  for (let i = 0; i < all.length; i += 1) {
    const other = all[i];
    if (other.ident === ident) {
      continue;
    }
    if (other.category !== anchor.category) {
      continue;
    }
    const share = jaccardBp(base, keywords(other.title));
    if (share <= 0) {
      continue;
    }
    scored.push([share, other.ident]);
  }
  scored.sort(comparePair);
  if (limit < scored.length) {
    return scored.slice(0, limit);
  }
  return scored;
}

module.exports = { keywords, jaccardBp, listArticles, relate };
