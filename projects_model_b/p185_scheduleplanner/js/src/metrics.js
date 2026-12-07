"use strict";

const { computeScore } = require("./domain");

function taskLine(task) {
  return `TASK id=${task.taskId} priority=${task.priority} effort=${task.effort} ` +
    `deadline=${task.deadline} category=${task.category} score=${computeScore(task)}`;
}

function rankLine(position, task) {
  return `RANK ${position} id=${task.taskId} score=${computeScore(task)} ` +
    `priority=${task.priority} deadline=${task.deadline}`;
}

function evaluateMetrics(tasks) {
  const count = tasks.length;
  if (count === 0) {
    return { count: 0, totalEffort: 0, meanEffort: 0, medianEffort: 0,
      p90Effort: 0, urgent: 0, topCategory: "none" };
  }
  const efforts = tasks.map((task) => task.effort).sort((left, right) => left - right);
  let total = 0;
  for (const effort of efforts) {
    total += effort;
  }
  let median = efforts[Math.floor(count / 2)];
  if (count % 2 === 0) {
    median = Math.floor((efforts[count / 2 - 1] + median) / 2);
  }
  const p90 = efforts[Math.min(count - 1, Math.floor((9 * count) / 10))];
  const urgent = tasks.filter((task) => task.deadline <= 7).length;
  const categories = Object.create(null);
  for (const task of tasks) {
    categories[task.category] = (categories[task.category] || 0) + 1;
  }
  const rankedCategories = Object.keys(categories).sort((left, right) => {
    const difference = categories[right] - categories[left];
    if (difference !== 0) {
      return difference;
    }
    return left < right ? -1 : 1;
  });
  return { count, totalEffort: total, meanEffort: Math.floor(total / count),
    medianEffort: median, p90Effort: p90, urgent,
    topCategory: rankedCategories[0] };
}

function reportLine(tasks) {
  const data = evaluateMetrics(tasks);
  return `REPORT count=${data.count} total_effort=${data.totalEffort} ` +
    `mean_effort=${data.meanEffort} median_effort=${data.medianEffort} ` +
    `p90_effort=${data.p90Effort} urgent=${data.urgent} top_category=${data.topCategory}`;
}

module.exports = { taskLine, rankLine, evaluateMetrics, reportLine };
