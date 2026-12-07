"use strict";

const { articleScore } = require("./domain");

function feedEntries(registry, preferences, topic, source, limit) {
  const rows = [];
  for (const article of registry.values()) {
    if (topic !== "*" && article.topic !== topic) continue;
    if (source !== "*" && article.source !== source) continue;
    const preference = preferences[article.topic] || 0;
    rows.push([articleScore(article, preference), article]);
  }
  rows.sort((left, right) => {
    if (right[0] !== left[0]) return right[0] - left[0];
    if (right[1].quality !== left[1].quality) return right[1].quality - left[1].quality;
    if (left[1].length !== right[1].length) return left[1].length - right[1].length;
    return left[1].id < right[1].id ? -1 : 1;
  });
  return rows.slice(0, limit);
}

function renderFeed(registry, preferences, topic, source, limit) {
  const rows = feedEntries(registry, preferences, topic, source, limit);
  const lines = [`FEED count=${rows.length} topic=${topic} source=${source}`];
  rows.forEach(([score, article], index) => {
    lines.push(`RANK pos=${index + 1} id=${article.id} topic=${article.topic} `
      + `source=${article.source} quality=${article.quality} `
      + `length=${article.length} score=${score}`);
  });
  lines.push("END FEED");
  return lines;
}

module.exports = { feedEntries, renderFeed };
