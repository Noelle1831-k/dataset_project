"use strict";

const WORD_CAP = 400;
const WORD_STEP = 3;
const BOOKMARK_BONUS = 250;
const SCORE_SHIFT = 10;

function effectiveTopicWeight(store, art) {
  const tw = store.topicWeight(art.topic);
  if (store.sourceW.has(art.source)) {
    const sw = store.sourceWeight(art.source);
    return Math.floor((tw * 3 + sw) / 4);
  }
  return tw;
}

function relevance(store, art) {
  const tw = effectiveTopicWeight(store, art);
  let words = art.words;
  if (words > WORD_CAP) {
    words = WORD_CAP;
  }
  const baseTerm = art.score * tw * 2;
  const wordTerm = words * WORD_STEP;
  const markTerm = art.bookmarked ? BOOKMARK_BONUS : 0;
  return Math.floor((baseTerm + wordTerm + markTerm) / SCORE_SHIFT);
}

function rankKey(store, art) {
  return [-relevance(store, art), -art.words, art.aid];
}

function compareTuple(a, b) {
  for (let i = 0; i < 3; i += 1) {
    if (a[i] !== b[i]) {
      if (a[i] < b[i]) {
        return -1;
      }
      return 1;
    }
  }
  return 0;
}

function tieBreak(a, b) {
  if (a[0] !== b[0]) {
    return a[0] > b[0] ? -1 : 1;
  }
  if (a[1] !== b[1]) {
    return a[1] > b[1] ? -1 : 1;
  }
  if (a[2] !== b[2]) {
    return a[2] < b[2] ? -1 : 1;
  }
  return 0;
}

function sortRows(rows) {
  const out = rows.slice();
  let i = 1;
  while (i < out.length) {
    const cur = out[i];
    let j = i - 1;
    while (j >= 0 && tieBreak(cur, out[j]) < 0) {
      out[j + 1] = out[j];
      j -= 1;
    }
    out[j + 1] = cur;
    i += 1;
  }
  return out;
}

function topK(store, k) {
  const pool = store.allIds().map((aid) => store.articles.get(aid));
  const decorated = pool.map((art) => [art, rankKey(store, art)]);
  decorated.sort((left, right) => compareTuple(left[1], right[1]));
  const picked = decorated.map((pair) => pair[0]);
  if (k < picked.length) {
    return picked.slice(0, k);
  }
  return picked;
}

function relOf(store, aid) {
  const art = store.get(aid);
  if (art === null) {
    return null;
  }
  return relevance(store, art);
}

module.exports = {
  WORD_CAP,
  WORD_STEP,
  BOOKMARK_BONUS,
  SCORE_SHIFT,
  effectiveTopicWeight,
  relevance,
  rankKey,
  compareTuple,
  tieBreak,
  sortRows,
  topK,
  relOf,
};
