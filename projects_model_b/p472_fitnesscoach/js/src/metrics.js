"use strict";
const domain = require("./domain");

function mean(total, sessions) {
  return sessions ? Math.floor(total / sessions) : 0;
}

function median(values) {
  if (!values.length) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const mid = Math.floor(ordered.length / 2);
  if (ordered.length % 2) return ordered[mid];
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function percentile90(values) {
  if (!values.length) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const index = Math.floor((9 * ordered.length + 9) / 10) - 1;
  return ordered[Math.max(0, index)];
}

function muscleText(client) {
  const parts = domain.MUSCLES
    .filter((muscle) => client.muscles[muscle] > 0)
    .map((muscle) => muscle + ":" + client.muscles[muscle]);
  return parts.length ? parts.join(",") : "-";
}

function renderReport(client) {
  const plan = client.plan === null ? "-" : client.plan[0] + "x" + client.plan[1];
  return "REPORT user=" + client.id + " goal=" + client.goal + " level=" + client.level
    + " equip=" + client.equip + " sessions=" + client.count + " volume=" + client.total
    + " mean=" + mean(client.total, client.count) + " median=" + median(client.sessions)
    + " p90=" + percentile90(client.sessions) + " best=" + client.best
    + " muscles=" + muscleText(client) + " plan=" + plan;
}

module.exports = { mean, median, percentile90, muscleText, renderReport };
