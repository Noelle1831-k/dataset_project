"use strict";

const BUDGET_MAX = 1000000000000;
const DEADLINE_MAX = 100000;
const PROGRESS_MAX = 10000;
const RISK_CRITICAL = 7000;
const RISK_WATCH = 3500;

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

function deadlinePressure(project) {
  if (project.progress >= PROGRESS_MAX) {
    return 0;
  }
  if (project.deadline <= 10) {
    return 2500;
  }
  if (project.deadline <= 30) {
    return 1200;
  }
  if (project.deadline <= 90) {
    return 500;
  }
  return 0;
}

function overspendBp(project) {
  const extra = project.spent - project.budget;
  if (extra <= 0) {
    return 0;
  }
  return Math.floor((extra * 10000) / project.budget);
}

function riskScore(project) {
  const deficit = PROGRESS_MAX - project.progress;
  const budgetRisk = Math.min(5000, Math.floor(overspendBp(project) / 2));
  let raw = Math.floor(deficit / 2) + budgetRisk + deadlinePressure(project);
  if (project.progress >= PROGRESS_MAX) {
    raw = Math.min(raw, 2500);
  }
  return clamp(raw, 0, 10000);
}

function deriveStatus(project) {
  if (project.progress >= PROGRESS_MAX) {
    return "done";
  }
  const risk = riskScore(project);
  if (risk >= RISK_CRITICAL) {
    return "critical";
  }
  if (risk >= RISK_WATCH) {
    return "watch";
  }
  return "healthy";
}

function buildProject(ident, budget, deadline) {
  return {
    ident: ident,
    budget: budget,
    deadline: deadline,
    progress: 0,
    spent: 0,
  };
}

function applyUpdate(project, progressDelta, spendDelta) {
  return {
    ident: project.ident,
    budget: project.budget,
    deadline: project.deadline,
    progress: clamp(project.progress + progressDelta, 0, PROGRESS_MAX),
    spent: Math.max(0, project.spent + spendDelta),
  };
}

module.exports = {
  BUDGET_MAX, DEADLINE_MAX, PROGRESS_MAX, RISK_CRITICAL, RISK_WATCH,
  clamp, riskScore, deriveStatus, buildProject, applyUpdate,
};
