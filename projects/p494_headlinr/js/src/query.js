"use strict";

const ranking = require("./ranking");

function findById(store, aid) {
  if (!store.has(aid)) {
    return null;
  }
  return store.get(aid);
}

function filterIds(store, topic, source) {
  const hits = [];
  for (const aid of store.allIds()) {
    const art = store.articles.get(aid);
    if (topic !== null && art.topic !== topic) {
      continue;
    }
    if (source !== null && art.source !== source) {
      continue;
    }
    hits.push(aid);
  }
  return hits;
}

function scanRange(store, lowWords, highWords) {
  const hits = [];
  for (const art of store.articles.values()) {
    if (art.words < lowWords) {
      continue;
    }
    if (art.words > highWords) {
      continue;
    }
    hits.push(art.aid);
  }
  hits.sort();
  return hits;
}

function listRows(store, topic, source) {
  const rows = [];
  for (const aid of filterIds(store, topic, source)) {
    const art = store.articles.get(aid);
    rows.push([aid, ranking.relevance(store, art)]);
  }
  return rows;
}

function searchTopicPrefix(store, prefix) {
  const hits = [];
  for (const aid of store.allIds()) {
    const art = store.articles.get(aid);
    if (art.topic.startsWith(prefix)) {
      hits.push(aid);
    }
  }
  return hits;
}

function detailLines(store, art) {
  const lines = [];
  lines.push("id=" + art.aid);
  lines.push("topic=" + art.topic);
  lines.push("source=" + art.source);
  lines.push("score=" + art.score);
  lines.push("words=" + art.words);
  lines.push("book=" + art.bookmarked);
  lines.push("rel=" + ranking.relevance(store, art));
  return lines;
}

function countBookmarked(store) {
  let total = 0;
  for (const art of store.articles.values()) {
    if (art.bookmarked) {
      total += 1;
    }
  }
  return total;
}

module.exports = {
  findById,
  filterIds,
  scanRange,
  listRows,
  searchTopicPrefix,
  detailLines,
  countBookmarked,
};
