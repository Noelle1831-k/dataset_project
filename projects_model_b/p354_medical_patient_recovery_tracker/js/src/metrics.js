"use strict";

const domain = require("./domain");

function mean(values) {
  if (values.length === 0) return 0;
  const total = values.reduce((sum, value) => sum + value, 0);
  return Math.floor(total / values.length);
}

function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function band(score) {
  if (score >= 800) return "strong";
  if (score >= 500) return "steady";
  if (score >= 250) return "guarded";
  return "critical";
}

function reportLine(patient) {
  return "REPORT id=" + patient.pid
    + " status=" + patient.status
    + " plan=" + patient.plan
    + " score=" + domain.scoreOf(patient)
    + " adherence_bps=" + domain.adherenceOf(patient)
    + " milestones=" + patient.milestones.length
    + " last_kind=" + domain.lastKind(patient)
    + " trend=" + domain.trendOf(patient)
    + " band=" + band(domain.scoreOf(patient));
}

function rowLine(patient) {
  return "ROW id=" + patient.pid
    + " status=" + patient.status
    + " plan=" + patient.plan
    + " score=" + domain.scoreOf(patient)
    + " adherence_bps=" + domain.adherenceOf(patient)
    + " milestones=" + patient.milestones.length;
}

function filterBlock(patients) {
  const scores = patients.map((patient) => domain.scoreOf(patient));
  const top = scores.length > 0 ? Math.max(...scores) : 0;
  const lines = ["FILTER count=" + patients.length + " mean=" + mean(scores)
    + " median=" + median(scores) + " max=" + top];
  for (const patient of patients) lines.push(rowLine(patient));
  return lines;
}

function leaderboardBlock(ranked) {
  const scores = ranked.map((entry) => domain.scoreOf(entry.patient));
  const lines = ["LEADERBOARD count=" + ranked.length + " mean=" + mean(scores)];
  for (const entry of ranked) {
    lines.push("RANK " + entry.position + " " + entry.patient.pid
      + " " + domain.scoreOf(entry.patient) + " " + band(domain.scoreOf(entry.patient)));
  }
  return lines;
}

module.exports = {
  mean,
  median,
  band,
  reportLine,
  rowLine,
  filterBlock,
  leaderboardBlock,
};
