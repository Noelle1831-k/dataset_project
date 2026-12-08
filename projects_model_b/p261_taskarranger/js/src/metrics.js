"use strict";

function computeMetrics(tasks) {
  const priorities = tasks.map((task) => task.priority).sort((left, right) => left - right);
  const total = tasks.length;
  let duration = 0;
  let pending = 0;
  for (const task of tasks) {
    duration += task.duration;
    if (task.status === "PENDING") {
      pending += 1;
    }
  }
  let average = 0;
  let median = 0;
  let p90 = 0;
  if (total > 0) {
    let priorityTotal = 0;
    for (const value of priorities) {
      priorityTotal += value;
    }
    average = Math.floor(priorityTotal / total);
    median = priorities[Math.floor((total - 1) / 2)];
    const rank = Math.floor((90 * total + 99) / 100);
    p90 = priorities[rank - 1];
  }
  return { total, pending, planned: total - pending, duration, average, median, p90 };
}

function reportLines(tasks) {
  const metrics = computeMetrics(tasks);
  return [
    `REPORT total=${metrics.total} pending=${metrics.pending} planned=${metrics.planned}`,
    `DURATION total=${metrics.duration}`,
    `PRIORITY avg=${metrics.average} median=${metrics.median} p90=${metrics.p90}`,
  ];
}

module.exports = { computeMetrics, reportLines };
