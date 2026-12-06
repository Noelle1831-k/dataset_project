"use strict";
const st = require("./store");
const QUALITY_WEIGHT = 5;
const FRESH_WEIGHT = 3;
const PREF_WEIGHT = 4;
const SCORE_DIVISOR = 12;

function scoreOf(article, prefBp) {
  let base = article.quality * QUALITY_WEIGHT;
  base += article.freshness * FRESH_WEIGHT;
  base += prefBp * PREF_WEIGHT;
  return Math.floor(base / SCORE_DIVISOR);
}

function better(left, right) {
  if (left.score !== right.score) {
    return left.score > right.score;
  }
  if (left.article.quality !== right.article.quality) {
    return left.article.quality > right.article.quality;
  }
  if (left.article.freshness !== right.article.freshness) {
    return left.article.freshness > right.article.freshness;
  }
  return left.article.id < right.article.id;
}

function insertRanked(chosen, candidate, limit) {
  let pos = 0;
  while (pos < chosen.length) {
    if (better(candidate, chosen[pos])) {
      break;
    }
    pos += 1;
  }
  if (pos >= limit) {
    return;
  }
  chosen.splice(pos, 0, candidate);
  if (chosen.length > limit) {
    chosen.pop();
  }
}

function recommend(catalog, user, limit) {
  const chosen = [];
  catalog.articles.forEach((article) => {
    const prefBp = st.prefWeight(catalog, user, article.topic);
    const candidate = { article, score: scoreOf(article, prefBp) };
    insertRanked(chosen, candidate, limit);
  });
  if (chosen.length === 0) {
    return "REC NONE";
  }
  const parts = [];
  for (let i = 0; i < chosen.length; i += 1) {
    parts.push(chosen[i].article.id + ":" + chosen[i].score);
  }
  return "REC " + parts.join(" ");
}

module.exports = {
  QUALITY_WEIGHT,
  FRESH_WEIGHT,
  PREF_WEIGHT,
  SCORE_DIVISOR,
  scoreOf,
  better,
  insertRanked,
  recommend,
};
