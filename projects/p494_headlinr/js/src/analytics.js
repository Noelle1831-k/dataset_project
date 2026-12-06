"use strict";

const ranking = require("./ranking");

function meanRelevance(store) {
  let total = 0;
  for (const art of store.articles.values()) {
    total += ranking.relevance(store, art);
  }
  if (store.articles.size === 0) {
    return 0;
  }
  return Math.floor(total / store.articles.size);
}

function maxRelevance(store) {
  let best = 0;
  let first = true;
  for (const art of store.articles.values()) {
    const val = ranking.relevance(store, art);
    if (first) {
      best = val;
      first = false;
    } else if (val > best) {
      best = val;
    }
  }
  return best;
}

function minRelevance(store) {
  let best = 0;
  let first = true;
  for (const art of store.articles.values()) {
    const val = ranking.relevance(store, art);
    if (first) {
      best = val;
      first = false;
    } else if (val < best) {
      best = val;
    }
  }
  return best;
}

function wordTotal(store) {
  let total = 0;
  for (const art of store.articles.values()) {
    total += art.words;
  }
  return total;
}

function statsBlock(store) {
  const rows = [];
  rows.push(["total", store.size()]);
  rows.push(["bookmarked", store.bookmarkCount]);
  rows.push(["topics", store.distinctTopics()]);
  rows.push(["sources", store.distinctSources()]);
  rows.push(["mean_rel", meanRelevance(store)]);
  rows.push(["max_rel", maxRelevance(store)]);
  return rows;
}

function formatStats(store) {
  const lines = [];
  for (const row of statsBlock(store)) {
    lines.push(row[0] + "=" + row[1]);
  }
  return lines;
}

function bucketCounts(store) {
  const buckets = [0, 0, 0, 0];
  for (const art of store.articles.values()) {
    if (art.score < 25) {
      buckets[0] += 1;
    } else if (art.score < 50) {
      buckets[1] += 1;
    } else if (art.score < 75) {
      buckets[2] += 1;
    } else {
      buckets[3] += 1;
    }
  }
  return buckets;
}

module.exports = {
  meanRelevance,
  maxRelevance,
  minRelevance,
  wordTotal,
  statsBlock,
  formatStats,
  bucketCounts,
};
