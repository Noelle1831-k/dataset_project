"use strict";

const {
  PROGRESS_MAX, RISK_CRITICAL, deriveStatus, riskScore,
} = require("./domain");

function integerMean(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function integerMedian(sortedValues) {
  if (sortedValues.length === 0) {
    return 0;
  }
  const middle = Math.floor(sortedValues.length / 2);
  if (sortedValues.length % 2 === 1) {
    return sortedValues[middle];
  }
  return Math.floor((sortedValues[middle - 1] + sortedValues[middle]) / 2);
}

function nearestRankP90(sortedValues) {
  if (sortedValues.length === 0) {
    return 0;
  }
  const index = Math.floor(((sortedValues.length - 1) * 9) / 10);
  return sortedValues[index];
}

function calculate(projects) {
  if (projects.length === 0) {
    return {
      count: 0, budget: 0, spent: 0, utilization: 0, avgProgress: 0,
      medianProgress: 0, p90Progress: 0, riskMean: 0, outliers: 0,
      done: 0, critical: 0,
    };
  }
  const progressValues = projects.map((project) => project.progress).sort((a, b) => a - b);
  let totalBudget = 0;
  let totalSpent = 0;
  let riskTotal = 0;
  let outliers = 0;
  let done = 0;
  let critical = 0;
  for (const project of projects) {
    totalBudget += project.budget;
    totalSpent += project.spent;
    const risk = riskScore(project);
    riskTotal += risk;
    if (risk >= RISK_CRITICAL) {
      outliers += 1;
    }
    if (project.progress >= PROGRESS_MAX) {
      done += 1;
    }
    if (deriveStatus(project) === "critical") {
      critical += 1;
    }
  }
  return {
    count: projects.length,
    budget: totalBudget,
    spent: totalSpent,
    utilization: totalBudget === 0 ? 0 : Math.floor((totalSpent * 10000) / totalBudget),
    avgProgress: integerMean(progressValues),
    medianProgress: integerMedian(progressValues),
    p90Progress: nearestRankP90(progressValues),
    riskMean: Math.floor(riskTotal / projects.length),
    outliers: outliers,
    done: done,
    critical: critical,
  };
}

function renderReport(projects) {
  const summary = calculate(projects);
  return "OK REPORT count=" + summary.count + " total_budget=" + summary.budget +
    " total_spent=" + summary.spent + " utilization_bp=" + summary.utilization +
    " avg_progress=" + summary.avgProgress + " median_progress=" + summary.medianProgress +
    " p90_progress=" + summary.p90Progress + " risk_mean=" + summary.riskMean +
    " outliers=" + summary.outliers + " done=" + summary.done +
    " critical=" + summary.critical;
}

function renderProject(project) {
  return "PROJECT id=" + project.ident + " status=" + deriveStatus(project) +
    " budget=" + project.budget + " deadline=" + project.deadline +
    " progress=" + project.progress + " spent=" + project.spent +
    " risk=" + riskScore(project);
}

module.exports = { calculate, renderReport, renderProject };
