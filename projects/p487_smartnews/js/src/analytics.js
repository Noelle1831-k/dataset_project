"use strict";
const query = require("./query");

function pickTop(counts) {
  let bestKey = null;
  let bestCount = 0;
  counts.forEach((count, key) => {
    if (bestKey === null || count > bestCount) {
      bestKey = key;
      bestCount = count;
    } else if (count === bestCount && key < bestKey) {
      bestKey = key;
    }
  });
  if (bestKey === null) {
    return "-";
  }
  return bestKey;
}

function integerMean(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function qualityTotal(catalog) {
  let total = 0;
  catalog.articles.forEach((article) => {
    total += article.quality;
  });
  return total;
}

function freshTotal(catalog) {
  let total = 0;
  catalog.articles.forEach((article) => {
    total += article.freshness;
  });
  return total;
}

function formatStats(catalog) {
  const count = catalog.articles.size;
  const topicCounts = query.countByTopic(catalog);
  const authorCounts = query.countByAuthor(catalog);
  const avgQuality = integerMean(qualityTotal(catalog), count);
  const avgFresh = integerMean(freshTotal(catalog), count);
  let topTopic = "-";
  let topAuthor = "-";
  if (count > 0) {
    topTopic = pickTop(topicCounts);
    topAuthor = pickTop(authorCounts);
  }
  return (
    "STATS articles=" +
    count +
    " topics=" +
    topicCounts.size +
    " authors=" +
    authorCounts.size +
    " prefs=" +
    catalog.prefs.size +
    " reads=" +
    query.totalReads(catalog) +
    " avg_quality=" +
    avgQuality +
    " avg_fresh=" +
    avgFresh +
    " top_topic=" +
    topTopic +
    " top_author=" +
    topAuthor
  );
}

module.exports = {
  pickTop,
  integerMean,
  qualityTotal,
  freshTotal,
  formatStats,
};
