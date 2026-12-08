"use strict";

function formatTask(task) {
  return `TASK id=${task.id} name=${task.name} prio=${task.prio} dur=${task.dur} `
    + `deadline=${task.deadline} status=${task.status} start=${task.start} end=${task.end}`;
}

function calculateReport(tasks, windowBegin, windowEnd) {
  const count = tasks.length;
  let scheduled = 0;
  let prioSum = 0;
  let durSum = 0;
  let planned = 0;
  const priorities = [];
  for (const task of tasks) {
    priorities.push(task.prio);
    prioSum += task.prio;
    durSum += task.dur;
    if (task.scheduled) {
      scheduled += 1;
      planned += task.dur;
    }
  }
  priorities.sort((left, right) => left - right);
  const unscheduled = count - scheduled;
  const meanBp = count === 0 ? 0 : Math.floor((prioSum * 10000) / count);
  const durMean = count === 0 ? 0 : Math.floor(durSum / count);
  let median = 0;
  let p90 = 0;
  if (count > 0) {
    const middle = Math.floor(count / 2);
    median = count % 2 === 1
      ? priorities[middle]
      : Math.floor((priorities[middle - 1] + priorities[middle]) / 2);
    const rank = Math.floor((9 * count + 9) / 10);
    p90 = priorities[Math.max(0, rank - 1)];
  }
  const span = windowEnd - windowBegin;
  const utilBp = span === 0 ? 0 : Math.floor((planned * 10000) / span);
  return `REPORT count=${count} scheduled=${scheduled} unscheduled=${unscheduled} `
    + `prio_mean_bp=${meanBp} dur_mean=${durMean} median_prio=${median} `
    + `p90_prio=${p90} planned=${planned} util_bp=${utilBp}`;
}

function renderTasks(tasks) {
  return tasks.length === 0 ? ["NONE"] : tasks.map(formatTask);
}

function renderReport(tasks, windowBegin, windowEnd) {
  return [calculateReport(tasks, windowBegin, windowEnd)];
}

module.exports = { formatTask, calculateReport, renderReport, renderTasks };
