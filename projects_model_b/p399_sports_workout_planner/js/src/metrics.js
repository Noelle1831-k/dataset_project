"use strict";

const { statusFor, tipFor } = require("./domain");

function planTotals(plan) {
  let totalVolume = 0;
  let totalStrain = 0;
  for (const session of plan.sessions) {
    totalVolume += session.volume;
    totalStrain += session.strain;
  }
  const count = plan.sessions.length;
  const average = count > 0 ? Math.floor(totalStrain / count) : 0;
  return { count, volume: totalVolume, strain: totalStrain, average };
}

function bestSession(plan) {
  let best = null;
  for (const session of plan.sessions) {
    if (best === null || session.volume > best.volume) {
      best = session;
    } else if (session.volume === best.volume && session.seq < best.seq) {
      best = session;
    }
  }
  return best;
}

function renderReport(plan) {
  const totals = planTotals(plan);
  const best = bestSession(plan);
  const status = statusFor(plan);
  return [
    "OK REPORT id=" +
      plan.planId +
      " sport=" +
      plan.sport +
      " goal=" +
      plan.goal +
      " weeks=" +
      plan.weeks +
      " weekly=" +
      plan.weekly +
      " sessions=" +
      totals.count +
      " capacity=" +
      plan.weeks * plan.weekly,
    "TOTALS volume=" +
      totals.volume +
      " strain=" +
      totals.strain +
      " avg_strain=" +
      totals.average,
    "BEST seq=" +
      (best === null ? 0 : best.seq) +
      " volume=" +
      (best === null ? 0 : best.volume) +
      " strain=" +
      (best === null ? 0 : best.strain),
    "STATUS " + status,
    "TIP " + tipFor(plan),
  ];
}

function renderRank(sport, metric, entries) {
  const lines = ["OK RANK sport=" + sport + " metric=" + metric + " count=" + entries.length];
  for (let index = 0; index < entries.length; index += 1) {
    const plan = entries[index][0];
    const value = entries[index][1];
    lines.push("RANK pos=" + (index + 1) + " id=" + plan.planId + " value=" + value);
  }
  return lines;
}

module.exports = { planTotals, bestSession, renderReport, renderRank };
