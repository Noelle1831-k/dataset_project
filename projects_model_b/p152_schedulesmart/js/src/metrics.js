"use strict";

function percentileIndex(count, percent) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor((count - 1) * percent / 100);
}

function summarize(tasks) {
  const total = tasks.length;
  if (total === 0) {
    return { total: 0, meanDuration: 0, medianDuration: 0, meanPriority: 0,
      p90Priority: 0, highPriority: 0 };
  }
  const durations = tasks.map((task) => task.duration).sort((a, b) => a - b);
  const priorities = tasks.map((task) => task.priority).sort((a, b) => a - b);
  let durationSum = 0;
  let prioritySum = 0;
  for (let index = 0; index < tasks.length; index += 1) {
    durationSum += tasks[index].duration;
    prioritySum += tasks[index].priority;
  }
  let median = durations[Math.floor(total / 2)];
  if (total % 2 === 0) {
    median = Math.floor((durations[total / 2 - 1] + durations[total / 2]) / 2);
  }
  const highPriority = tasks.filter((task) => task.priority >= 80).length;
  return { total, meanDuration: Math.floor(durationSum / total),
    medianDuration: median, meanPriority: Math.floor(prioritySum / total),
    p90Priority: priorities[percentileIndex(total, 90)], highPriority };
}

function renderReport(stats) {
  return `REPORT total=${stats.total} mean_duration=${stats.meanDuration} ` +
    `median_duration=${stats.medianDuration} mean_priority=${stats.meanPriority} ` +
    `p90_priority=${stats.p90Priority} high_priority=${stats.highPriority}`;
}

module.exports = { percentileIndex, summarize, renderReport };
