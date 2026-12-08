"use strict";

function orderRuns(runs) {
  return runs.slice().sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.driver < right.driver) {
      return -1;
    }
    return left.driver > right.driver ? 1 : 0;
  });
}

function filterRuns(runs, car, minimum) {
  return orderRuns(runs.filter((run) => {
    const carMatches = car === "all" || run.car === car;
    return carMatches && run.score >= minimum;
  }));
}

function leaderboard(runs, top) {
  return orderRuns(runs).slice(0, top);
}

function scanRange(runs, low, high) {
  return orderRuns(runs).filter((run) => run.score >= low && run.score <= high);
}

module.exports = { orderRuns, filterRuns, leaderboard, scanRange };
