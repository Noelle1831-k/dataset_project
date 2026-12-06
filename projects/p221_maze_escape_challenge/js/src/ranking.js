"use strict";

const { parsePositive } = require("./parser");

const MAX_RANK = 100;

function orderedRuns(runs) {
  const copy = runs.slice();
  copy.sort((a, b) => {
    if (a.ticks !== b.ticks) {
      return a.ticks - b.ticks;
    }
    if (a.moves !== b.moves) {
      return a.moves - b.moves;
    }
    if (a.level !== b.level) {
      return b.level - a.level;
    }
    return a.runId - b.runId;
  });
  return copy;
}

function rankLines(game, token) {
  const count = parsePositive(token, MAX_RANK);
  if (count === null) {
    return ["ERR ARG"];
  }
  const ordered = orderedRuns(game.runs);
  if (ordered.length === 0) {
    return ["RANK EMPTY"];
  }
  const shown = ordered.slice(0, count);
  const lines = [`RANK ${shown.length}`];
  let position = 1;
  for (const run of shown) {
    lines.push(`${position} level=${run.level} ticks=${run.ticks} moves=${run.moves} run=${run.runId}`);
    position += 1;
  }
  return lines;
}

module.exports = { MAX_RANK, orderedRuns, rankLines };
