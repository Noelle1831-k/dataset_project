"use strict";

const { ROLE_PRO, ROLE_STUDENT } = require("./domain");
const { compareText } = require("./registry");

function meanBp(values) {
  if (values.length === 0) return 0;
  let total = 0;
  for (const value of values) total += value;
  return Math.floor((total * 100) / values.length);
}

function medianValue(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile90(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const index = Math.floor((90 * ordered.length + 99) / 100) - 1;
  return ordered[index];
}

function searchSummary(matched, returned, rows) {
  const scores = rows.map((row) => row.score);
  const yoe = rows.map((row) => row.yoe);
  return `SUMMARY matched=${matched} returned=${returned} avgscore_bp=${meanBp(scores)} ` +
    `median_yoe=${medianValue(yoe)} p90_yoe=${percentile90(yoe)}`;
}

function renderReport(registry) {
  const users = Object.values(registry.users);
  const active = users.filter((row) => row.active);
  const students = active.filter((row) => row.role === ROLE_STUDENT);
  const pros = active.filter((row) => row.role === ROLE_PRO);
  const pending = registry.statusCount("pending");
  const accepted = registry.statusCount("accepted");
  const declined = registry.statusCount("declined");
  const resolved = accepted + declined;
  const acceptBp = resolved === 0 ? 0 : Math.floor((accepted * 10000) / resolved);
  const yoeValues = pros.map((row) => row.yoe);
  const fieldCounts = {};
  for (const row of pros) {
    fieldCounts[row.field] = (fieldCounts[row.field] || 0) + 1;
  }
  let topField = "none";
  let topCount = 0;
  for (const field of Object.keys(fieldCounts).sort(compareText)) {
    if (fieldCounts[field] > topCount) {
      topField = field;
      topCount = fieldCounts[field];
    }
  }
  return [
    `REPORT users=${users.length} active=${active.length} students=${students.length} pros=${pros.length}`,
    `REQUESTS total=${Object.keys(registry.requests).length} pending=${pending} ` +
      `accepted=${accepted} declined=${declined} accept_bp=${acceptBp}`,
    `YOE count=${yoeValues.length} avg_bp=${meanBp(yoeValues)} median=${medianValue(yoeValues)} ` +
      `p90=${percentile90(yoeValues)} max=${yoeValues.length === 0 ? 0 : Math.max(...yoeValues)}`,
    `FIELDS distinct=${Object.keys(fieldCounts).length} top=${topField}:${topCount}`,
  ];
}

module.exports = { meanBp, medianValue, percentile90, searchSummary, renderReport };
