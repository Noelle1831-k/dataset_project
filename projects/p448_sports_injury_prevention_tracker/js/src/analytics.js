"use strict";

// Exact integer aggregate statistics and prevention scoring.
function summarize(injuries) {
  const count = injuries.length;
  let severitySum = 0;
  let daysSum = 0;
  let recoverySum = 0;
  for (const record of injuries) {
    severitySum += record.severity;
    daysSum += record.days;
    recoverySum += record.recovery;
  }
  if (count === 0) {
    return { count: 0, avgSev: 0, days: 0, avgRec: 100 };
  }
  return {
    count,
    avgSev: Math.floor(severitySum / count),
    days: daysSum,
    avgRec: Math.floor(recoverySum / count),
  };
}

function scoreOf(athlete, injuries) {
  const summary = summarize(injuries);
  let severitySum = 0;
  for (const record of injuries) {
    severitySum += record.severity;
  }
  let raw = athlete.level * 100 + summary.avgRec * 2 + Math.floor(athlete.planValue / 10);
  raw -= severitySum * 25 + Math.floor(summary.days / 2);
  if (raw > 0) {
    return raw;
  }
  return 0;
}

function statsLine(state) {
  const injuries = Array.from(state.injuries.values());
  const summary = summarize(injuries);
  const avgRec = summary.count === 0 ? 0 : summary.avgRec;
  return "STATS " + state.athleteCount() + " " + state.exerciseCount() + " " +
    summary.count + " " + summary.avgSev + " " + avgRec + " " + summary.days;
}

module.exports = { summarize, scoreOf, statsLine };
