"use strict";

const { STATUS_LIVE } = require("./domain");
const { preferenceKey, compareText } = require("./registry");

function filterArticles(articles, criteria) {
  const rows = [];
  for (const article of articles) {
    if (criteria.topic !== null && article.topic !== criteria.topic) continue;
    if (criteria.source !== null && article.source !== criteria.source) continue;
    if (criteria.status !== null && article.status !== criteria.status) continue;
    if (article.score < criteria.min_score) continue;
    rows.push(article);
  }
  rows.sort((a, b) => (b.score - a.score) || (b.quality - a.quality) || compareText(a.id, b.id));
  return rows;
}

function relevanceFor(article, weight) {
  return 2 * article.score + article.quality + article.freshness +
    Math.floor((weight * article.score) / 100);
}

function rankRecommendations(articles, prefs, user, limit) {
  const weights = new Map();
  for (const pref of prefs) {
    if (pref.user === user) weights.set(preferenceKey(user, pref.topic), pref.weight);
  }
  const ranked = [];
  for (const article of articles) {
    if (article.status !== STATUS_LIVE) continue;
    const weight = weights.get(preferenceKey(user, article.topic));
    if (weight === undefined) continue;
    ranked.push({ article, relevance: relevanceFor(article, weight) });
  }
  ranked.sort((left, right) => (right.relevance - left.relevance) ||
    (right.article.quality - left.article.quality) ||
    compareText(left.article.id, right.article.id));
  return ranked.slice(0, limit);
}

function topArticle(articles) {
  if (articles.length === 0) return null;
  return [...articles].sort((a, b) =>
    (b.score - a.score) || (b.quality - a.quality) || compareText(a.id, b.id))[0];
}

function topTopic(counts) {
  if (counts.size === 0) return { name: null, count: 0 };
  const entries = [...counts.entries()];
  entries.sort((left, right) => (right[1] - left[1]) || compareText(left[0], right[0]));
  return { name: entries[0][0], count: entries[0][1] };
}

module.exports = { filterArticles, relevanceFor, rankRecommendations, topArticle, topTopic };
