"use strict";

function evaluateDashboard(tasks, owner) {
  const owned = tasks.filter((task) => task.owner === owner);
  const total = owned.length;
  let done = 0;
  let open = 0;
  let totalPoints = 0;
  let donePoints = 0;
  for (const task of owned) {
    totalPoints += task.points;
    if (task.status === "DONE") {
      done += 1;
      donePoints += task.points;
    } else {
      open += 1;
    }
  }
  const values = owned.map((task) => task.points).sort((a, b) => a - b);
  const median = total > 0 ? values[Math.floor((total - 1) / 2)] : 0;
  const p90Index = total > 0 ? Math.floor((9 * total + 9) / 10) - 1 : 0;
  const p90 = total > 0 ? values[p90Index] : 0;
  const completion = total > 0 ? Math.floor((done * 10000) / total) : 0;
  return { member: owner, tasks: total, open, done, points: totalPoints,
    donePoints, completion, median, p90 };
}

function renderTask(task) {
  return "TASK " + task.taskId + " " + task.owner + " " + task.priority + " " +
    task.points + " " + task.due + " " + task.status;
}

function renderDashboard(summary) {
  return "MEMBER " + summary.member + " TASKS " + summary.tasks + " OPEN " +
    summary.open + " DONE " + summary.done + " POINTS " + summary.points +
    " DONE_POINTS " + summary.donePoints + " COMPLETION " + summary.completion +
    " MEDIAN " + summary.median + " P90 " + summary.p90;
}

function renderRank(position, row) {
  return "RANK " + position + " " + row.owner + " DONE " + row.doneCount +
    " POINTS " + row.donePoints;
}

function renderCount(count) {
  return "COUNT " + count;
}

module.exports = { evaluateDashboard, renderTask, renderDashboard, renderRank, renderCount };
