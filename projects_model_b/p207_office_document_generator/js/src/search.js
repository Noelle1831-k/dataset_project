"use strict";

const { documentScore } = require("./domain");
const { parseIntStrict, parsePairs } = require("./lexer");

function matches(doc, kind, style, minWords) {
  if (kind !== undefined && doc.kind !== kind) {
    return false;
  }
  if (style !== undefined && doc.style !== style) {
    return false;
  }
  if (minWords !== undefined && doc.words < minWords) {
    return false;
  }
  return true;
}

function applyFilter(registry, args) {
  const pairs = parsePairs(args, ["kind", "style", "minwords"]);
  let minWords;
  if (Object.prototype.hasOwnProperty.call(pairs, "minwords")) {
    minWords = parseIntStrict(pairs.minwords, 0, 100000);
  }
  const lines = [];
  for (const doc of registry.allDocs()) {
    if (matches(doc, pairs.kind, pairs.style, minWords)) {
      lines.push("DOC id=" + doc.docId + " score=" + documentScore(doc));
    }
  }
  return ["OK filter count=" + lines.length].concat(lines);
}

function rankDocuments(registry, limit) {
  const ordered = registry.allDocs().slice().sort((left, right) => {
    const delta = documentScore(right) - documentScore(left);
    if (delta !== 0) {
      return delta;
    }
    if (left.docId < right.docId) {
      return -1;
    }
    return left.docId > right.docId ? 1 : 0;
  });
  return ordered.slice(0, limit);
}

function applyRank(registry, args) {
  const pairs = parsePairs(args, ["k"]);
  let limit = 5;
  if (Object.prototype.hasOwnProperty.call(pairs, "k")) {
    limit = parseIntStrict(pairs.k, 1, 100);
  }
  const lines = [];
  const ranked = rankDocuments(registry, limit);
  ranked.forEach((doc, index) => {
    lines.push("RANK " + (index + 1) + " id=" + doc.docId + " score=" + documentScore(doc));
  });
  lines.push("OK rank count=" + ranked.length);
  return lines;
}

module.exports = { matches, applyFilter, rankDocuments, applyRank };
