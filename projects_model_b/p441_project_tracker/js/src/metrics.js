"use strict";

const domain = require("./domain");

function computeMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const size = ordered.length;
  const mid = Math.floor(size / 2);
  if (size % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function collectStats(registry) {
  const projects = registry.allProjects();
  let count = 0;
  let budgetTotal = 0;
  let progressTotal = 0;
  let riskTotal = 0;
  const progressValues = [];
  for (const project of projects) {
    count += 1;
    budgetTotal += project.budget;
    progressTotal += project.progress;
    riskTotal += domain.riskOf(project);
    progressValues.push(project.progress);
  }
  const budgetMean = count > 0 ? Math.floor(budgetTotal / count) : 0;
  const progressMean = count > 0 ? Math.floor(progressTotal / count) : 0;
  const counts = registry.statusCounts();
  return {
    count,
    budget_total: budgetTotal,
    budget_mean: budgetMean,
    progress_mean: progressMean,
    progress_median: computeMedian(progressValues),
    risk_total: riskTotal,
    status_open: counts.OPEN,
    status_hold: counts.HOLD,
    status_done: counts.DONE,
  };
}

function formatReport(stats) {
  return "REPORT count=" + stats.count + " budget_total=" + stats.budget_total +
    " budget_mean=" + stats.budget_mean + " progress_mean=" + stats.progress_mean +
    " progress_median=" + stats.progress_median + " risk_total=" + stats.risk_total +
    " status_open=" + stats.status_open + " status_hold=" + stats.status_hold +
    " status_done=" + stats.status_done;
}

function buildReport(registry) {
  const stats = collectStats(registry);
  const lines = [formatReport(stats)];
  for (const project of registry.allProjects()) {
    if (domain.isStalled(project)) {
      lines.push("ALERT id=" + project.pid + " reason=STALLED");
    }
  }
  return lines;
}

module.exports = { computeMedian, collectStats, formatReport, buildReport };
