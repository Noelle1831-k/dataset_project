'use strict';

function topCompare(rowA, rowB) {
  const taskA = rowA.task;
  const taskB = rowB.task;
  if (taskA.prio !== taskB.prio) {
    return taskA.prio > taskB.prio ? -1 : 1;
  }
  const left = taskA.done * taskB.dur;
  const right = taskB.done * taskA.dur;
  if (left !== right) {
    return left > right ? -1 : 1;
  }
  if (taskA.deadline !== taskB.deadline) {
    return taskA.deadline < taskB.deadline ? -1 : 1;
  }
  if (rowA.id < rowB.id) {
    return -1;
  }
  if (rowA.id > rowB.id) {
    return 1;
  }
  return 0;
}

function rankTasks(rows) {
  const copy = rows.slice();
  copy.sort(topCompare);
  return copy;
}

function planCompare(rowA, rowB) {
  if (rowA.task.prio !== rowB.task.prio) {
    return rowA.task.prio > rowB.task.prio ? -1 : 1;
  }
  if (rowA.task.deadline !== rowB.task.deadline) {
    return rowA.task.deadline < rowB.task.deadline ? -1 : 1;
  }
  if (rowA.id < rowB.id) {
    return -1;
  }
  if (rowA.id > rowB.id) {
    return 1;
  }
  return 0;
}

function sortForPlan(rows) {
  const copy = rows.slice();
  copy.sort(planCompare);
  return copy;
}

function pickWithin(rows, budget) {
  let used = 0;
  let cursor = 0;
  const placed = [];
  const skipped = [];
  for (const row of rows) {
    if (row.left <= budget - used) {
      placed.push({ id: row.id, cursor, left: row.left });
      cursor += row.left;
      used += row.left;
    } else {
      skipped.push({ id: row.id, left: row.left });
    }
  }
  return { placed, skipped, used };
}

module.exports = {
  topCompare,
  rankTasks,
  planCompare,
  sortForPlan,
  pickWithin,
};
