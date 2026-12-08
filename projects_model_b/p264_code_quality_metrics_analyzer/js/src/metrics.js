"use strict";

function computeScore(project) {
  const complexityScore = 10000 - project.complexity * 10;
  const raw =
    project.coverage * 35 +
    project.style * 25 +
    (10000 - project.duplication) * 25 +
    complexityScore * 15;
  return Math.floor(raw / 1000);
}

function gradeFor(score) {
  if (score >= 850) return "excellent";
  if (score >= 700) return "healthy";
  if (score >= 500) return "watch";
  return "critical";
}

function alertsFor(project) {
  const alerts = [];
  if (project.duplication >= 3000) alerts.push("DUP");
  if (project.coverage < 7000) alerts.push("COV");
  if (project.style < 7500) alerts.push("STYLE");
  if (project.complexity >= 750) alerts.push("CMPLX");
  return alerts;
}

function mutationLine(action, project, fieldName = "", value = 0) {
  let base = `OK ${action} id=${project.projectId}`;
  if (fieldName) base += ` field=${fieldName} value=${value}`;
  const score = computeScore(project);
  return `${base} score=${score} grade=${gradeFor(score)}`;
}

function reportLine(project) {
  const score = computeScore(project);
  const alertText = alertsFor(project).join(",") || "NONE";
  return (
    `REPORT id=${project.projectId} complexity=${project.complexity} ` +
    `duplication=${project.duplication} coverage=${project.coverage} ` +
    `style=${project.style} score=${score} grade=${gradeFor(score)} alerts=${alertText}`
  );
}

function projectLine(project) {
  const score = computeScore(project);
  return (
    `PROJECT id=${project.projectId} complexity=${project.complexity} ` +
    `duplication=${project.duplication} coverage=${project.coverage} ` +
    `style=${project.style} score=${score} grade=${gradeFor(score)}`
  );
}

function rankLine(rank, project) {
  return `RANK ${rank} id=${project.projectId} score=${computeScore(project)}`;
}

function rollbackLine(applied, remaining) {
  return `ROLLBACK applied=${applied} history=${remaining}`;
}

module.exports = {
  computeScore,
  gradeFor,
  alertsFor,
  mutationLine,
  reportLine,
  projectLine,
  rankLine,
  rollbackLine,
};
