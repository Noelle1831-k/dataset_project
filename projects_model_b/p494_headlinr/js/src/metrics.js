"use strict";

const { articleScore } = require("./domain");

function summarize(registry) {
  const articles = registry.values();
  if (articles.length === 0) {
    return { articles: 0, topics: 0, sources: 0, mean: 0, median: 0,
      p90: 0, words: 0, top: "-" };
  }
  const values = articles.map((article) => article.quality).sort((a, b) => a - b);
  const count = values.length;
  const total = values.reduce((sum, value) => sum + value, 0);
  const mean = Math.floor(total / count);
  let median = values[Math.floor(count / 2)];
  if (count % 2 === 0) {
    median = Math.floor((values[count / 2 - 1] + values[count / 2]) / 2);
  }
  const rank = Math.ceil(90 * count / 100) - 1;
  const p90 = values[Math.max(0, rank)];
  const topicCounts = {};
  const sources = new Set();
  let words = 0;
  for (const article of articles) {
    topicCounts[article.topic] = (topicCounts[article.topic] || 0) + 1;
    sources.add(article.source);
    words += article.length;
  }
  const top = Object.entries(topicCounts).sort((left, right) => {
    if (right[1] !== left[1]) return right[1] - left[1];
    return left[0] < right[0] ? -1 : 1;
  })[0][0];
  return { articles: count, topics: Object.keys(topicCounts).length,
    sources: sources.size, mean, median, p90, words, top };
}

function renderReport(registry, preferences) {
  const data = summarize(registry);
  let best = 0;
  for (const article of registry.values()) {
    best = Math.max(best, articleScore(article, preferences[article.topic] || 0));
  }
  return [`REPORT articles=${data.articles} topics=${data.topics} sources=${data.sources} `
    + `mean=${data.mean} median=${data.median} p90=${data.p90} top=${data.top} `
    + `words=${data.words} best=${best}`, "END REPORT"];
}

module.exports = { summarize, renderReport };
