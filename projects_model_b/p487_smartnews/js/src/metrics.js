"use strict";

const { topArticle, topTopic } = require("./search");

function formatArticle(article) {
  return `ARTICLE id=${article.id} topic=${article.topic} source=${article.source} ` +
    `score=${article.score} quality=${article.quality} ` +
    `freshness=${article.freshness} status=${article.status}`;
}

function qualitySummary(articles) {
  if (articles.length === 0) return { avg_bp: 0, median_bp: 0, min: 0, max: 0 };
  const values = articles.map((article) => article.quality).sort((a, b) => a - b);
  let total = 0;
  for (const value of values) total += value;
  const size = values.length;
  const middle = Math.floor(size / 2);
  const average = Math.floor((total * 100) / size);
  const median = size % 2 === 1
    ? values[middle] * 100
    : (values[middle - 1] + values[middle]) * 5000;
  return { avg_bp: average, median_bp: median, min: values[0], max: values[size - 1] };
}

function reportLines(registry) {
  const articles = registry.articles();
  const live = articles.filter((article) => article.status === "live").length;
  const muted = articles.length - live;
  const summary = qualitySummary(articles);
  const leader = topArticle(articles);
  const topic = topTopic(registry.topicCounts());
  return [
    `REPORT articles=${articles.length} live=${live} muted=${muted} ` +
      `users=${registry.userCount()} prefs=${registry.prefCount()}`,
    `QUALITY avg_bp=${summary.avg_bp} median_bp=${summary.median_bp} ` +
      `min=${summary.min} max=${summary.max}`,
    `TOP_ARTICLE id=${leader === null ? "-" : leader.id}`,
    `TOPIC name=${topic.name === null ? "-" : topic.name} count=${topic.count}`,
  ];
}

module.exports = { formatArticle, qualitySummary, reportLines };
