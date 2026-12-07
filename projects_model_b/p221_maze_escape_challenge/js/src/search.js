"use strict";

const metrics = require("./metrics");

function filterRuns(runs, predicate) {
  return runs.filter(predicate);
}

function byStatus(runs, status) {
  return runs.filter((run) => run.status === status);
}

function countWithSteps(runs, minimum) {
  return runs.filter((run) => run.steps >= minimum).length;
}

function scanRange(runs, lowSteps, highSteps) {
  if (lowSteps > highSteps) {
    return [];
  }
  return runs.filter((run) => run.steps >= lowSteps && run.steps <= highSteps);
}

function rankRuns(runs, limit = 3) {
  const scored = runs.map((run) => ({ value: metrics.scoreRun(run), run }));
  scored.sort((left, right) => {
    if (left.value !== right.value) {
      return right.value - left.value;
    }
    if (left.run.steps !== right.run.steps) {
      return left.run.steps - right.run.steps;
    }
    return left.run.runId - right.run.runId;
  });
  return limit <= 0 ? [] : scored.slice(0, limit);
}

module.exports = { filterRuns, byStatus, countWithSteps, scanRange, rankRuns };
