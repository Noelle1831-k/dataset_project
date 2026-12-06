"use strict";

// Integer-only aggregate statistics for notebooks.

const { countActive, countArchived } = require("./query");
const { notesInNotebook } = require("./store");

function computeStats(state, notebook) {
  let total = 0;
  let scoreSum = 0;
  let maxScore = 0;
  const uniqueTags = [];
  for (const note of notesInNotebook(state, notebook)) {
    total += 1;
    scoreSum += note.score;
    if (note.score > maxScore) {
      maxScore = note.score;
    }
    for (const tag of note.tags) {
      if (!uniqueTags.includes(tag)) {
        uniqueTags.push(tag);
      }
    }
  }
  const archived = countArchived(state, notebook);
  const active = countActive(state, notebook);
  const average = total > 0 ? Math.floor(scoreSum / total) : 0;
  return {
    total,
    archived,
    active,
    avg: average,
    max: maxScore,
    tags: uniqueTags.length,
  };
}

function formatStats(stats) {
  return `OK total=${stats.total} arch=${stats.archived} active=${stats.active} ` +
    `avg=${stats.avg} max=${stats.max} tags=${stats.tags}`;
}

module.exports = { computeStats, formatStats };
