"use strict";

const query = require("./query");

function averageProgress(state) {
  const count = state.liveCount();
  if (count === 0) {
    return 0;
  }
  return Math.floor(query.progressTotal(state) / count);
}

function stats(state) {
  const total = state.liveCount();
  const raw = query.statusCounts(state);
  return {
    projects: total,
    active: raw[0],
    done: raw[1],
    late: raw[2],
    avgProgress: averageProgress(state),
    totalSpent: query.spentTotal(state),
    budgetLeft: query.budgetLeft(state)
  };
}

function statsLine(state) {
  const row = stats(state);
  let line = "STATS projects=" + row.projects;
  line += " active=" + row.active;
  line += " done=" + row.done;
  line += " late=" + row.late;
  line += " avg_progress=" + row.avgProgress;
  line += " total_spent=" + row.totalSpent;
  line += " budget_left=" + row.budgetLeft;
  return line;
}

function completionRate(state) {
  const total = state.liveCount();
  if (total === 0) {
    return 0;
  }
  const done = query.statusCounts(state)[1];
  return Math.floor((done * 100) / total);
}

module.exports = {
  averageProgress: averageProgress,
  stats: stats,
  statsLine: statsLine,
  completionRate: completionRate
};
