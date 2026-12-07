'use strict';

const { remaining, taskStatus } = require('./store');

function collectTasks(state, status) {
  const rows = [];
  for (const [taskId, task] of state.tasks) {
    if (status === null || taskStatus(task) === status) {
      rows.push({ id: taskId, task });
    }
  }
  return rows;
}

function openCandidates(state) {
  const rows = [];
  for (const row of collectTasks(state, 'OPEN')) {
    const left = remaining(row.task);
    if (left > 0) {
      rows.push({ id: row.id, task: row.task, left });
    }
  }
  return rows;
}

function totals(state) {
  let totalDur = 0;
  let totalDone = 0;
  let doneCount = 0;
  const durations = [];
  for (const [taskId, task] of state.tasks) {
    totalDur += task.dur;
    totalDone += task.done;
    durations.push(task.dur);
    if (taskStatus(task) === 'DONE') {
      doneCount += 1;
    }
  }
  let habitSum = 0;
  let bestStreak = 0;
  for (const [name, habit] of state.habits) {
    habitSum += habit.count;
    if (habit.best > bestStreak) {
      bestStreak = habit.best;
    }
  }
  return {
    count: state.tasks.size,
    done: doneCount,
    open: state.tasks.size - doneCount,
    totalDur,
    totalDone,
    durations,
    habits: state.habits.size,
    habitSum,
    bestStreak,
  };
}

module.exports = {
  collectTasks,
  openCandidates,
  totals,
};
