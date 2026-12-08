"use strict";

const { canvasScore, patternName } = require("./domain");
const { leaderboard } = require("./search");

function averageScore(canvases) {
  if (canvases.length === 0) {
    return 0;
  }
  let total = 0;
  for (const canvas of canvases) {
    total += canvasScore(canvas);
  }
  return Math.floor(total / canvases.length);
}

function formatFilter(canvases) {
  const lines = ["COUNT " + canvases.length];
  for (const canvas of canvases) {
    const line = "MATCH " + canvas.id + " " + canvas.tone + " " +
      patternName(canvas) + " " + canvasScore(canvas);
    lines.push(line);
  }
  return lines;
}

function formatReport(registry) {
  const canvases = registry.all();
  const lines = [
    "TOTAL " + registry.count(),
    "PATTERNED " + registry.patternedCount(),
    "AVG_SCORE " + averageScore(canvases),
  ];
  const ranked = leaderboard(canvases, 3);
  if (ranked.length === 0) {
    lines.push("TOP none");
  } else {
    let rank = 1;
    for (const canvas of ranked) {
      lines.push("TOP " + rank + " " + canvas.id + " " + canvasScore(canvas));
      rank += 1;
    }
  }
  return lines;
}

module.exports = { averageScore, formatFilter, formatReport };
