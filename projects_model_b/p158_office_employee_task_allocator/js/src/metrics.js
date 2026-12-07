"use strict";

function meanX100(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor((total * 100) / values.length);
}

function medianX100(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle] * 100;
  }
  return (ordered[middle - 1] + ordered[middle]) * 50;
}

function percentileX100(values, percent) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const index = Math.floor(((ordered.length - 1) * percent) / 100);
  return ordered[index] * 100;
}

function countOutliers(loads) {
  const meanLoad = meanX100(loads);
  let count = 0;
  for (const load of loads) {
    if (load * 100 > Math.floor((meanLoad * 3) / 2)) {
      count += 1;
    }
  }
  return count;
}

function evaluateMetrics(registry) {
  const counts = registry.counts();
  const capacity = registry.totalCapacity();
  const effort = registry.assignedEffort();
  const utilization = capacity === 0 ? 0 : Math.floor((effort * 10000) / capacity);
  const skills = registry.listEmployees().map((employee) => employee.skill);
  const loads = registry.listEmployees().map((employee) => employee.load);
  const efforts = registry.listTasks().map((task) => task.effort);
  return [
    `REPORT employees=${counts.employees} tasks=${counts.tasks} ` +
      `open=${counts.open} active=${counts.active} complete=${counts.complete}`,
    `UTIL bps=${utilization}`,
    `SKILL_MEAN x100=${meanX100(skills)}`,
    `LOAD_MEDIAN x100=${medianX100(loads)}`,
    `EFFORT_P90 x100=${percentileX100(efforts, 90)}`,
    `OUTLIERS count=${countOutliers(loads)}`,
  ];
}

module.exports = { meanX100, medianX100, percentileX100, countOutliers, evaluateMetrics };
