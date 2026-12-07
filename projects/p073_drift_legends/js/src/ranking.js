"use strict";

function better(left, right) {
  if (left.score !== right.score) {
    return left.score > right.score;
  }
  return left.runId < right.runId;
}

function rankRuns(runs, limit) {
  const ordered = runs.slice();
  let index = 1;
  while (index < ordered.length) {
    const current = ordered[index];
    let pos = index - 1;
    while (pos >= 0 && better(current, ordered[pos])) {
      ordered[pos + 1] = ordered[pos];
      pos -= 1;
    }
    ordered[pos + 1] = current;
    index += 1;
  }
  const shown = limit < ordered.length ? limit : ordered.length;
  return ordered.slice(0, shown);
}

function formatRank(entries) {
  const lines = ["RANK " + entries.length];
  let position = 1;
  for (const entry of entries) {
    lines.push(
      position + " " + entry.runId + " " + entry.score + " " + entry.car + " " + entry.track
    );
    position += 1;
  }
  return lines;
}

module.exports = { better, rankRuns, formatRank };
