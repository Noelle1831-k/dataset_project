"use strict";

const store = require("./store");
const query = require("./query");

function scoreDoc(doc) {
  return store.docScore(doc);
}

function compare(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  if (left.id === right.id) {
    return 0;
  }
  return left.id < right.id ? -1 : 1;
}

function rankDocs(state, docType, limit) {
  const entries = [];
  const docs = query.docsOfType(state, docType);
  for (let i = 0; i < docs.length; i += 1) {
    const doc = docs[i];
    const total = store.docCost(doc);
    const bonus = store.TYPE_BONUS[doc.type] + doc.title.length * 2;
    entries.push({ id: doc.id, score: total * 10 + doc.blocks.length * 7 + bonus });
  }
  entries.sort(compare);
  if (limit < entries.length) {
    entries.splice(limit, entries.length - limit);
  }
  return entries;
}

function topOne(state, docType) {
  const ranked = rankDocs(state, docType, 1);
  if (ranked.length === 0) {
    return null;
  }
  return ranked[0];
}

function formatRank(entries) {
  const lines = ["RANK " + entries.length];
  for (let i = 0; i < entries.length; i += 1) {
    lines.push(entries[i].id + " " + entries[i].score);
  }
  return lines;
}

function mergeRuns(runs) {
  const merged = [];
  while (runs.length > 0) {
    let bestIndex = 0;
    for (let i = 1; i < runs.length; i += 1) {
      if (runs[i].length > 0 && compare(runs[i][0], runs[bestIndex][0]) < 0) {
        bestIndex = i;
      }
    }
    if (runs[bestIndex].length === 0) {
      runs.splice(bestIndex, 1);
      continue;
    }
    merged.push(runs[bestIndex].shift());
    if (runs[bestIndex].length === 0) {
      runs.splice(bestIndex, 1);
    }
  }
  return merged;
}

module.exports = { scoreDoc, compare, rankDocs, topOne, formatRank, mergeRuns };
