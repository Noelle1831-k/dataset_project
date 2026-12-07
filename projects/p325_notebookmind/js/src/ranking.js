"use strict";

const { ideasOnPage, inboundStrength } = require("./query");

function weightScore(idea) {
  return idea.weight * 10;
}

function ideaScore(store, idea) {
  const strength = inboundStrength(store, idea.id);
  return weightScore(idea) + strength * 3;
}

function rankPage(store, page, limit, kind) {
  const candidates = [];
  for (const idea of ideasOnPage(store, page)) {
    if (kind !== "*" && idea.kind !== kind) {
      continue;
    }
    candidates.push({ idea, score: ideaScore(store, idea) });
  }
  candidates.sort((a, b) => {
    if (a.score !== b.score) {
      return b.score - a.score;
    }
    return a.idea.id - b.idea.id;
  });
  return candidates.slice(0, limit);
}

function formatRank(rows) {
  const lines = ["RANK " + String(rows.length)];
  for (const row of rows) {
    lines.push("ITEM " + String(row.idea.id) + " " + String(row.score));
  }
  return lines;
}

module.exports = { weightScore, ideaScore, rankPage, formatRank };
