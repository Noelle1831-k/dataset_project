"use strict";

const { THREAT_TYPES, STATUS_ACTIVE, STATUS_MITIGATED } = require("./parser");

function statsLine(store) {
  const alerts = store.sortedAlerts();
  const total = alerts.length;
  let active = 0;
  let mitigated = 0;
  let sevSum = 0;
  let scoreSum = 0;
  let maxScore = 0;
  const counts = {};
  for (const atype of THREAT_TYPES) {
    counts[atype] = 0;
  }
  for (const alert of alerts) {
    if (alert.status === STATUS_ACTIVE) {
      active += 1;
    } else if (alert.status === STATUS_MITIGATED) {
      mitigated += 1;
    }
    sevSum += alert.severity;
    scoreSum += alert.score;
    if (alert.score > maxScore) {
      maxScore = alert.score;
    }
    counts[alert.atype] += 1;
  }
  let avgSev = 0;
  let avgScore = 0;
  if (total > 0) {
    avgSev = Math.floor(sevSum / total);
    avgScore = Math.floor(scoreSum / total);
  }
  const parts = [];
  for (const atype of THREAT_TYPES) {
    parts.push(atype + ":" + counts[atype]);
  }
  return "STATS total=" + total + " active=" + active +
    " mitigated=" + mitigated + " avg_sev=" + avgSev +
    " avg_score=" + avgScore + " max_score=" + maxScore +
    " types=" + parts.join(",");
}

module.exports = { statsLine };
