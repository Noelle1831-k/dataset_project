"use strict";
// Statistical rollups and canonical protocol output formatters.

const {
  colonyCapacity, colonyScore, structureLevel,
} = require("./domain");

const STRUCTURE_ORDER = ["extractor", "farm", "habitat", "lab", "solar"];

function summarize(scores) {
  if (scores.length === 0) {
    return { count: 0, mean: 0, median: 0 };
  }
  const ordered = scores.slice().sort((left, right) => left - right);
  const count = ordered.length;
  const total = ordered.reduce((sum, value) => sum + value, 0);
  const mean = Math.floor(total / count);
  let median;
  if (count % 2 === 1) {
    median = ordered[Math.floor(count / 2)];
  } else {
    median = Math.floor((ordered[count / 2 - 1] + ordered[count / 2]) / 2);
  }
  return { count, mean, median };
}

function structureSummary(colony) {
  const parts = [];
  for (const kind of STRUCTURE_ORDER) {
    const level = structureLevel(colony, kind);
    if (level > 0) {
      parts.push(`${kind}:${level}`);
    }
  }
  return parts.length > 0 ? parts.join(",") : "none";
}

function statusLine(colony) {
  return `STATUS id=${colony.id} planet=${colony.planet} tick=${colony.tick}`
    + ` pop=${colony.pop}/${colonyCapacity(colony)} credits=${colony.credits}`
    + ` minerals=${colony.minerals} food=${colony.food} oxygen=${colony.oxygen}`
    + ` research=${colony.research} structures=${structureSummary(colony)}`
    + ` score=${colonyScore(colony)}`;
}

function rankLines(colonies) {
  if (colonies.length === 0) {
    return ["RANK count=0 mean=0 median=0"];
  }
  const scores = colonies.map((colony) => colonyScore(colony));
  const summary = summarize(scores);
  const lines = [`RANK count=${summary.count} mean=${summary.mean} median=${summary.median}`];
  colonies.forEach((colony, index) => {
    lines.push(`#${index + 1} ${colony.id} score=${colonyScore(colony)}`);
  });
  return lines;
}

module.exports = {
  STRUCTURE_ORDER,
  summarize,
  structureSummary,
  statusLine,
  rankLines,
};
