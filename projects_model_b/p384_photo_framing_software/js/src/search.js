"use strict";

// Predicate scanning, deterministic ordering, and top-k projection.
const { DomainError, sortFrames } = require("./domain");

function own(object, key) {
  return Object.prototype.hasOwnProperty.call(object, key);
}

function validateRanges(clauses) {
  const minWidth = own(clauses, "min_width") ? clauses.min_width : 0;
  const maxWidth = own(clauses, "max_width") ? clauses.max_width : 2000;
  const minScore = own(clauses, "min_score") ? clauses.min_score : 0;
  const maxScore = own(clauses, "max_score") ? clauses.max_score : 100000;
  if (minWidth > maxWidth || minScore > maxScore) throw new DomainError("ARG");
}

function matches(frame, clauses) {
  if (own(clauses, "style") && frame.style !== clauses.style) return false;
  if (own(clauses, "effect") && frame.effect !== clauses.effect) return false;
  const score = frame.score();
  const minWidth = own(clauses, "min_width") ? clauses.min_width : 0;
  const maxWidth = own(clauses, "max_width") ? clauses.max_width : 2000;
  const minScore = own(clauses, "min_score") ? clauses.min_score : 0;
  const maxScore = own(clauses, "max_score") ? clauses.max_score : 100000;
  return frame.width >= minWidth && frame.width <= maxWidth &&
    score >= minScore && score <= maxScore;
}

function filterFrames(frames, clauses) {
  validateRanges(clauses);
  let chosen = frames.filter((frame) => matches(frame, clauses));
  chosen = sortFrames(chosen, own(clauses, "sort") ? clauses.sort : "score");
  if (own(clauses, "limit")) chosen = chosen.slice(0, clauses.limit);
  const lines = [`FILTER count=${chosen.length}`];
  for (const frame of chosen) lines.push(frame.row());
  return lines.join("\n");
}

function leaderboard(frames, limit) {
  const chosen = sortFrames(frames, "score").slice(0, limit);
  const lines = [`LEADERBOARD count=${chosen.length}`];
  let rank = 1;
  for (const frame of chosen) {
    lines.push(`${rank} ${frame.frameId} score=${frame.score()} width=${frame.width}`);
    rank += 1;
  }
  return lines.join("\n");
}

module.exports = { filterFrames, leaderboard, validateRanges };
