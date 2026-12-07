"use strict";

const { STATUS_DETECTED, STATUS_QUARANTINED, STATUS_REMOVED } = require("./parser");

function activeRecords(store) {
  const active = [];
  const records = store.values();
  for (let i = 0; i < records.length; i += 1) {
    if (records[i].status !== STATUS_REMOVED) {
      active.push(records[i]);
    }
  }
  return active;
}

function summarize(store) {
  const records = store.values();
  let detected = 0;
  let quarantined = 0;
  let removed = 0;
  for (let i = 0; i < records.length; i += 1) {
    const status = records[i].status;
    if (status === STATUS_DETECTED) {
      detected += 1;
    } else if (status === STATUS_QUARANTINED) {
      quarantined += 1;
    } else if (status === STATUS_REMOVED) {
      removed += 1;
    }
  }
  const active = activeRecords(store);
  let byteTotal = 0;
  let severityTotal = 0;
  let maximum = 0;
  let risk = 0;
  const severities = [];
  for (let i = 0; i < active.length; i += 1) {
    const threat = active[i];
    byteTotal += threat.size;
    severityTotal += threat.severity;
    if (threat.severity > maximum) {
      maximum = threat.severity;
    }
    risk += threat.severity * 1000000;
    severities.push(threat.severity);
  }
  risk += byteTotal;
  const count = active.length;
  const mean = count > 0 ? Math.floor(severityTotal / count) : 0;
  let median = 0;
  if (count > 0) {
    severities.sort((left, right) => left - right);
    median = severities[Math.floor((count - 1) / 2)];
  }
  const fields = [
    "total=" + String(store.total()),
    "active=" + String(count),
    "detected=" + String(detected),
    "quarantined=" + String(quarantined),
    "removed=" + String(removed),
    "bytes=" + String(byteTotal),
    "mean=" + String(mean),
    "median=" + String(median),
    "max=" + String(maximum),
    "risk=" + String(risk),
  ];
  return "STATS " + fields.join(" ");
}

module.exports = { activeRecords, summarize };
