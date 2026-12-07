"use strict";

const { statusOf, isAlerting } = require("./domain");

function utilizationBp(actual, budget) {
  if (budget <= 0) {
    return 0;
  }
  return Math.floor((actual * 10000) / budget);
}

function medianValue(values) {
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

function percentile90(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((9 * (ordered.length - 1)) / 10)];
}

function renderReport(task) {
  const util = utilizationBp(task.actual, task.budget);
  const alert = isAlerting(task) ? 1 : 0;
  return `REPORT ${task.id} ${task.name} ${task.category} ${task.budget} ` +
    `${task.actual} ${util} ${task.sessions} ${task.alertAt} ` +
    `${statusOf(task)} ${alert}`;
}

function evaluateMetrics(tasks) {
  const count = tasks.length;
  let totalActual = 0;
  let totalBudget = 0;
  let alerts = 0;
  const values = [];
  for (const task of tasks) {
    totalActual += task.actual;
    totalBudget += task.budget;
    values.push(task.actual);
    if (isAlerting(task)) {
      alerts += 1;
    }
  }
  const average = count === 0 ? 0 : Math.floor(totalActual / count);
  return `SUMMARY ${count} ${totalActual} ${totalBudget} ${average} ` +
    `${medianValue(values)} ${percentile90(values)} ${alerts}`;
}

function renderRank(position, task) {
  const util = utilizationBp(task.actual, task.budget);
  const alert = isAlerting(task) ? 1 : 0;
  return `RANK ${position} ${task.id} ${task.actual} ${util} ` +
    `${task.sessions} ${alert}`;
}

function renderLeaderboardHeader(selector, shown) {
  return `LEADERBOARD ${selector} ${shown}`;
}

module.exports = {
  utilizationBp,
  medianValue,
  percentile90,
  renderReport,
  evaluateMetrics,
  renderRank,
  renderLeaderboardHeader,
};
