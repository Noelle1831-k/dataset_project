"use strict";

function medianDuration(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function basisPoints(numerator, denominator) {
  if (denominator <= 0) {
    return 0;
  }
  return Math.floor((numerator * 10000) / denominator);
}

function computeStats(tasks) {
  let total = tasks.length;
  let pending = 0;
  let scheduled = 0;
  let done = 0;
  let allDuration = 0;
  let workload = 0;
  let doneDuration = 0;
  let prioritySum = 0;
  let late = 0;
  const durations = [];
  for (const task of tasks) {
    allDuration += task.duration;
    prioritySum += task.priority;
    durations.push(task.duration);
    if (task.status === 0) {
      pending += 1;
      workload += task.duration;
    } else if (task.status === 1) {
      scheduled += 1;
      workload += task.duration;
    } else {
      done += 1;
      doneDuration += task.duration;
      if (task.finish > task.deadline) {
        late += 1;
      }
    }
  }
  return {
    total,
    pending,
    scheduled,
    done,
    duration: allDuration,
    workload,
    late,
    median: medianDuration(durations),
    priorityBp: total > 0 ? Math.floor((prioritySum * 1000) / total) : 0,
    completionBp: basisPoints(done, total),
    utilizationBp: basisPoints(doneDuration, allDuration),
  };
}

function statsLines(tasks) {
  const stats = computeStats(tasks);
  return [
    "TOTAL " + stats.total,
    "PENDING " + stats.pending,
    "SCHEDULED " + stats.scheduled,
    "DONE " + stats.done,
    "DURATION " + stats.duration,
    "WORKLOAD " + stats.workload,
    "LATE " + stats.late,
    "MEDIAN_DURATION " + stats.median,
    "PRIORITY_BP " + stats.priorityBp,
    "COMPLETION_BP " + stats.completionBp,
    "UTILIZATION_BP " + stats.utilizationBp,
  ];
}

module.exports = { medianDuration, basisPoints, computeStats, statsLines };
