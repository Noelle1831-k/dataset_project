'use strict';

const { gapOf } = require('./domain');

const SORT_KEYS = ['progress', 'gap', 'due', 'id'];

function passesFilters(goal, status, minBp) {
  if (status !== undefined && goal.status() !== status) {
    return false;
  }
  if (minBp !== undefined && goal.progressBp() < minBp) {
    return false;
  }
  return true;
}

function filterGoals(goalList, status, minBp) {
  return goalList.filter((goal) => passesFilters(goal, status, minBp));
}

function buildComparator(sortName) {
  return (left, right) => {
    let diff = 0;
    if (sortName === 'progress') {
      diff = right.progressBp() - left.progressBp();
    } else if (sortName === 'gap') {
      diff = gapOf(left.fundedCents, left.targetCents) -
        gapOf(right.fundedCents, right.targetCents);
    } else if (sortName === 'due') {
      diff = left.dueDay - right.dueDay;
    }
    if (diff !== 0) {
      return diff;
    }
    if (left.goalId < right.goalId) {
      return -1;
    }
    return left.goalId > right.goalId ? 1 : 0;
  };
}

function buildLeaderboard(goalList, sortName, top, status, minBp) {
  const selected = filterGoals(goalList, status, minBp);
  const ordered = selected.slice().sort(buildComparator(sortName));
  return { rows: ordered.slice(0, top), count: selected.length };
}

function formatLeaderboard(sortName, top, count, rows) {
  const lines = [`LEADERBOARD sort=${sortName} top=${top} count=${count}`];
  let rank = 0;
  for (const goal of rows) {
    rank += 1;
    lines.push(`RANK ${rank} id=${goal.goalId} progress_bp=${goal.progressBp()} ` +
      `gap=${gapOf(goal.fundedCents, goal.targetCents)} due=${goal.dueDay}`);
  }
  return lines;
}

function bestBy(goalList, sortName) {
  if (goalList.length === 0) {
    return undefined;
  }
  return goalList.slice().sort(buildComparator(sortName))[0];
}

module.exports = { SORT_KEYS, passesFilters, filterGoals, buildComparator,
  buildLeaderboard, formatLeaderboard, bestBy };
