"use strict";

const { taskEnd, taskScore, taskStatus } = require("./domain");

function renderTask(task) {
  return `TASK id=${task.id} title=${task.title} priority=${task.priority} ` +
    `duration=${task.duration} start=${task.start} end=${taskEnd(task)} ` +
    `progress=${task.progress} status=${taskStatus(task)}`;
}

function renderRank(position, task) {
  return `RANK rank=${position} id=${task.id} score=${taskScore(task)} ` +
    `progress=${task.progress} status=${taskStatus(task)}`;
}

function computeReport(tasks) {
  const count = tasks.length;
  if (count === 0) {
    return {
      tasks: 0, pending: 0, active: 0, done: 0, total_minutes: 0,
      avg_progress: 0, median_duration: 0, p90_start: 0, outliers: 0,
      utilization_bps: 0,
    };
  }
  let pending = 0;
  let active = 0;
  let done = 0;
  let totalMinutes = 0;
  let progressTotal = 0;
  for (const task of tasks) {
    const status = taskStatus(task);
    if (status === "PENDING") pending += 1;
    if (status === "ACTIVE") active += 1;
    if (status === "DONE") done += 1;
    totalMinutes += task.duration;
    progressTotal += task.progress;
  }
  const durations = tasks.map((task) => task.duration).sort((a, b) => a - b);
  const medianDuration = durations[Math.floor((count - 1) / 2)];
  const starts = tasks.map((task) => task.start).sort((a, b) => a - b);
  const p90Index = Math.floor((9 * count + 9) / 10) - 1;
  const p90Start = starts[Math.max(0, p90Index)];
  const meanDuration = Math.floor(totalMinutes / count);
  const outliers = tasks.filter((task) => task.duration > 2 * meanDuration).length;
  return {
    tasks: count, pending, active, done, total_minutes: totalMinutes,
    avg_progress: Math.floor(progressTotal / count),
    median_duration: medianDuration, p90_start: p90Start, outliers,
    utilization_bps: Math.floor(totalMinutes * 10000 / 1440),
  };
}

function renderReport(tasks) {
  const values = computeReport(tasks);
  return `OK REPORT tasks=${values.tasks} pending=${values.pending} ` +
    `active=${values.active} done=${values.done} ` +
    `total_minutes=${values.total_minutes} ` +
    `avg_progress=${values.avg_progress} ` +
    `median_duration=${values.median_duration} ` +
    `p90_start=${values.p90_start} outliers=${values.outliers} ` +
    `utilization_bps=${values.utilization_bps}`;
}

module.exports = { renderTask, renderRank, computeReport, renderReport };
