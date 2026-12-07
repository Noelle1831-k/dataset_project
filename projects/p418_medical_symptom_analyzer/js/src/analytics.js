"use strict";

function uniqueSymptoms(conditions) {
  const seen = new Set();
  for (const condition of conditions) {
    for (const symptom of condition.symptoms) {
      seen.add(symptom);
    }
  }
  return seen;
}

function topMatchCondition(cases) {
  const counts = new Map();
  for (const item of cases) {
    for (const pair of item.matches) {
      const condId = pair[0];
      counts.set(condId, (counts.get(condId) || 0) + 1);
    }
  }
  const ids = Array.from(counts.keys()).sort();
  let bestId = "-";
  let bestCount = 0;
  for (const condId of ids) {
    const count = counts.get(condId);
    if (count > bestCount) {
      bestId = condId;
      bestCount = count;
    }
  }
  return bestId;
}

function globalStats(store) {
  const conditions = Array.from(store.conditions.values());
  let totalSeverity = 0;
  let totalCost = 0;
  for (const condition of conditions) {
    totalSeverity += condition.severity;
    totalCost += condition.cost;
  }
  const count = conditions.length;
  const avgSeverity = count ? Math.floor(totalSeverity / count) : 0;
  const avgCost = count ? Math.floor(totalCost / count) : 0;
  const symptoms = uniqueSymptoms(conditions);
  const topId = topMatchCondition(store.cases);
  return "STATS conditions=" + count + " symptoms=" + symptoms.size +
    " cases=" + store.cases.length + " avg_severity=" + avgSeverity +
    " avg_cost=" + avgCost + " top_condition=" + topId;
}

function patientStats(store, patient) {
  const cases = [];
  const symptoms = new Set();
  let totalMatch = 0;
  let matchCount = 0;
  for (const item of store.cases) {
    if (item.patient !== patient) {
      continue;
    }
    cases.push(item);
    for (const symptom of item.symptoms) {
      symptoms.add(symptom);
    }
    for (const pair of item.matches) {
      totalMatch += pair[1];
      matchCount += 1;
    }
  }
  const avgMatch = matchCount ? Math.floor(totalMatch / matchCount) : 0;
  const topId = topMatchCondition(cases);
  return "PSTATS " + patient + " cases=" + cases.length +
    " symptoms=" + symptoms.size + " avg_match=" + avgMatch +
    " top_condition=" + topId;
}

module.exports = { uniqueSymptoms, topMatchCondition, globalStats, patientStats };
