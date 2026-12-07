"use strict";

function evaluateMetrics(registry, patient) {
  const plan = registry.getPlan(patient);
  const sessions = registry.sessionsFor(patient);
  if (plan === null) return null;
  if (sessions.length === 0) return {};
  const count = sessions.length;
  let completionTotal = 0;
  let adherenceTotal = 0;
  let painTotal = 0;
  let outliers = 0;
  const reps = [];
  for (const item of sessions) {
    let completion = Math.floor((item.reps * 10000) / plan.goal);
    if (completion > 10000) completion = 10000;
    completionTotal += completion;
    adherenceTotal += item.adherence;
    painTotal += item.pain * 10;
    reps.push(item.reps);
    if (item.reps > plan.goal * 2) outliers += 1;
  }
  const completionBp = Math.floor(completionTotal / count);
  const adherence = Math.floor(adherenceTotal / count);
  const painTenths = Math.floor(painTotal / count);
  const ordered = reps.slice().sort((a, b) => a - b);
  let medianReps = 0;
  if (count % 2 === 1) {
    medianReps = ordered[Math.floor(count / 2)];
  } else {
    medianReps = Math.floor(
      (ordered[count / 2 - 1] + ordered[count / 2]) / 2);
  }
  let rankIndex = Math.floor((90 * count + 99) / 100) - 1;
  if (rankIndex < 0) rankIndex = 0;
  const p90Reps = ordered[rankIndex];
  let painQuality = 100 - painTenths;
  if (painQuality < 0) painQuality = 0;
  const completion = Math.floor(completionBp / 100);
  const score = Math.floor(
    (completion * 55 + adherence * 35 + painQuality * 10) / 100);
  return { sessions: count, completionBp, completion, adherence, painTenths,
    medianReps, p90Reps, outliers, score };
}

function formatPatientReport(patient, stats, alertCount) {
  return "REPORT patient=" + patient + " sessions=" + stats.sessions +
    " completion=" + stats.completion + " adherence=" + stats.adherence +
    " pain_tenths=" + stats.painTenths + " median_reps=" + stats.medianReps +
    " p90_reps=" + stats.p90Reps + " outliers=" + stats.outliers +
    " score=" + stats.score + " alerts=" + alertCount;
}

function formatRank(position, patient, stats) {
  return "RANK pos=" + position + " patient=" + patient +
    " score=" + stats.score + " sessions=" + stats.sessions +
    " adherence=" + stats.adherence;
}

module.exports = { evaluateMetrics, formatPatientReport, formatRank };
