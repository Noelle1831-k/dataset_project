const { allMinutes, progressBps } = require("./analytics");

function goalMetrics(state, goal) {
  const minutes = allMinutes(state, goal.id);
  return { gid: goal.id, progress: progressBps(minutes, goal.target), minutes };
}

function rankCompare(left, right) {
  if (left.progress !== right.progress) {
    return right.progress - left.progress;
  }
  if (left.minutes !== right.minutes) {
    return right.minutes - left.minutes;
  }
  return left.gid - right.gid;
}

function rankRows(state) {
  const rows = [];
  for (const goal of state.goals) {
    rows.push(goalMetrics(state, goal));
  }
  rows.sort(rankCompare);
  return rows;
}

function rankGoals(state, limit) {
  return rankRows(state).slice(0, limit).map((row, index) =>
    `RANK ${index + 1} ${row.gid} ${row.progress} ${row.minutes}`);
}

module.exports = { goalMetrics, rankCompare, rankRows, rankGoals };
