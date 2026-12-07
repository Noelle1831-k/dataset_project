"use strict";

function matches(task, status, minPriority) {
  if (status !== "ANY" && task.status !== status) return false;
  return task.priority >= minPriority;
}

function compareTasks(left, right) {
  if (left.priority !== right.priority) return right.priority - left.priority;
  if (left.due !== right.due) return left.due - right.due;
  return left.taskId.localeCompare(right.taskId);
}

function filterTasks(tasks, status, minPriority) {
  return tasks.filter((task) => matches(task, status, minPriority)).sort(compareTasks);
}

function compareRows(left, right) {
  if (left.donePoints !== right.donePoints) return right.donePoints - left.donePoints;
  if (left.doneCount !== right.doneCount) return right.doneCount - left.doneCount;
  return left.owner.localeCompare(right.owner);
}

function leaderboard(tasks, limit) {
  const names = Array.from(new Set(tasks.map((task) => task.owner))).sort();
  const rows = names.map((owner) => {
    const done = tasks.filter((task) => task.owner === owner && task.status === "DONE");
    return {
      owner,
      doneCount: done.length,
      donePoints: done.reduce((total, task) => total + task.points, 0),
    };
  });
  rows.sort(compareRows);
  return rows.slice(0, limit);
}

module.exports = { filterTasks, leaderboard };
