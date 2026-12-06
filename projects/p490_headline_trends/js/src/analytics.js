"use strict";
// Aggregate statistics and report line formatting.

const { divTrunc } = require("./parser");
const { scoreOf } = require("./ranking");

function computeStats(store) {
  let totalViews = 0;
  let totalSent = 0;
  const scores = [];
  const catViews = new Map();
  const all = store.values();
  for (let i = 0; i < all.length; i += 1) {
    const article = all[i];
    totalViews += article.views;
    totalSent += article.sentiment;
    scores.push(scoreOf(article, store.clock));
    if (catViews.has(article.category)) {
      catViews.set(article.category,
        catViews.get(article.category) + article.views);
    } else {
      catViews.set(article.category, article.views);
    }
  }
  const count = scores.length;
  if (count === 0) {
    return [0, 0, 0, 0, "none"];
  }
  const meanSent = divTrunc(totalSent, count);
  scores.sort((a, b) => a - b);
  let median = 0;
  if (count % 2 === 1) {
    median = scores[(count - 1) / 2];
  } else {
    median = Math.floor((scores[count / 2 - 1] + scores[count / 2]) / 2);
  }
  let topCategory = "none";
  let bestViews = -1;
  const keys = Array.from(catViews.keys()).sort();
  for (let i = 0; i < keys.length; i += 1) {
    const views = catViews.get(keys[i]);
    if (views > bestViews) {
      bestViews = views;
      topCategory = keys[i];
    }
  }
  return [count, totalViews, meanSent, median, topCategory];
}

function statsLine(store) {
  const stats = computeStats(store);
  return "STATS " + stats[0] + " " + stats[1] + " " + stats[2] + " " +
    stats[3] + " " + stats[4];
}

module.exports = { computeStats, statsLine };
