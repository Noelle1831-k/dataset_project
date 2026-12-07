"use strict";

function buildStats(bank, now) {
  let taskCount = 0;
  let openCount = 0;
  let doneCount = 0;
  let load = 0;
  let progressSum = 0;
  let prioritySum = 0;
  let maxPriority = 0;
  let overdue = 0;
  let index = 0;
  while (index < bank.tasks.length) {
    const task = bank.tasks[index];
    taskCount += 1;
    progressSum += task.progress;
    prioritySum += task.priority;
    if (task.priority > maxPriority) {
      maxPriority = task.priority;
    }
    if (task.done) {
      doneCount += 1;
    } else {
      openCount += 1;
      load += task.duration;
      if (task.deadline < now) {
        overdue += 1;
      }
    }
    index += 1;
  }
  let averageProgress = 0;
  let averagePriority = 0;
  if (taskCount > 0) {
    averageProgress = Math.floor(progressSum / taskCount);
    averagePriority = Math.floor(prioritySum / taskCount);
  }
  return {
    count: taskCount,
    open: openCount,
    done: doneCount,
    load,
    avgprog: averageProgress,
    avgpri: averagePriority,
    maxpri: maxPriority,
    overdue,
  };
}

function statsRows(bank, now) {
  const values = buildStats(bank, now);
  return [
    `COUNT ${values.count}`,
    `OPEN ${values.open}`,
    `DONE ${values.done}`,
    `LOAD ${values.load}`,
    `AVGPROG ${values.avgprog}`,
    `AVGPRI ${values.avgpri}`,
    `MAXPRI ${values.maxpri}`,
    `OVERDUE ${values.overdue}`,
  ];
}

module.exports = { buildStats, statsRows };
