"use strict";

const { focusMuscle } = require("./search");

const MAX_SCORE = 1000;

function average(values) {
  if (values.length === 0) return 0;
  const total = values.reduce((acc, value) => acc + value, 0);
  return Math.floor(total / values.length);
}

function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const mid = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[mid];
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function bestScore(values) {
  if (values.length === 0) return 0;
  return values.reduce((acc, value) => (value > acc ? value : acc), values[0]);
}

function summarize(registry, uid) {
  const profile = registry.getProfile(uid);
  const logs = registry.userLogs(uid);
  const scores = logs.map((entry) => entry.score);
  const minutes = logs.reduce((acc, entry) => acc + entry.minutes, 0);
  const denom = profile.minutes * Math.max(1, logs.length);
  const adherence = Math.min(100, Math.floor((minutes * 100) / denom));
  return {
    uid, logs: logs.length, minutes,
    avg: average(scores), median: median(scores), best: bestScore(scores),
    adherence, focus: focusMuscle(registry, uid)
  };
}

function renderReport(row) {
  return "OK REPORT uid=" + row.uid + " logs=" + row.logs + " minutes=" + row.minutes
    + " avg=" + row.avg + " median=" + row.median + " best=" + row.best
    + " adherence=" + row.adherence + " focus=" + row.focus;
}

function renderFilter(rows) {
  const lines = ["OK FILTER count=" + rows.length];
  rows.forEach((ex) => {
    lines.push("EX " + ex.exId + " " + ex.name + " " + ex.muscle + " "
      + ex.minutes + " " + ex.intensity + " " + ex.equip);
  });
  return lines;
}

function renderLeaderboard(rows) {
  const lines = ["OK LEADERBOARD count=" + rows.length];
  rows.forEach((row, index) => {
    lines.push("LB " + (index + 1) + " " + row.uid + " score=" + row.score
      + " minutes=" + row.minutes + " logs=" + row.logs);
  });
  return lines;
}

function scoreFor(minutes, effort, planned) {
  if (planned <= 0) return 0;
  return Math.min(MAX_SCORE, Math.floor((minutes * effort * 100) / planned));
}

module.exports = { average, median, summarize, renderReport, renderFilter, renderLeaderboard, scoreFor, MAX_SCORE };
