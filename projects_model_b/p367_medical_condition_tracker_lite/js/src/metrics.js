"use strict";

const { avgSymptomX100, bandFor, burden, symptomMinutesSum } = require("./domain");
const { compareIds } = require("./registry");
const { rankBurden } = require("./search");

const SYMPTOM_TOP = 3;

function symptomRollup(record) {
  const groups = new Map();
  for (const item of record.symptoms) {
    if (!groups.has(item.name)) {
      groups.set(item.name, { count: 0, severity: 0, minutes: 0 });
    }
    const group = groups.get(item.name);
    group.count += 1;
    group.severity += item.severity;
    group.minutes += item.minutes;
  }
  const rows = [];
  for (const [name, group] of groups) {
    rows.push({ name, count: group.count, severity: group.severity, minutes: group.minutes });
  }
  rows.sort((left, right) => {
    if (left.count !== right.count) {
      return right.count - left.count;
    }
    if (left.severity !== right.severity) {
      return right.severity - left.severity;
    }
    return compareIds(left.name, right.name);
  });
  return rows.slice(0, SYMPTOM_TOP);
}

function reportAll(registry) {
  const totals = registry.totals();
  const average = totals.count === 0 ? 0 : Math.floor(totals.severitySum * 100 / totals.count);
  const lines = [
    `OK REPORT scope=ALL count=${totals.count} logs=${totals.logs} minutes=${totals.minutes} ` +
    `avg_severity_x100=${average} high=${totals.high} moderate=${totals.moderate} low=${totals.low}`,
  ];
  const leaders = rankBurden(registry.allRecords(), 3);
  for (let index = 0; index < leaders.length; index += 1) {
    const record = leaders[index];
    lines.push(
      `TOP rank=${index + 1} id=${record.id} burden=${burden(record)} severity=${record.severity}`
    );
  }
  return lines;
}

function reportCondition(record) {
  const lines = [
    `OK REPORT id=${record.id} condition=${record.name} severity=${record.severity} ` +
    `duration=${record.duration} updates=${record.updates} logs=${record.symptoms.length} ` +
    `avg_symptom_x100=${avgSymptomX100(record)} minutes=${symptomMinutesSum(record)} ` +
    `burden=${burden(record)} band=${bandFor(record.severity)}`,
  ];
  const rows = symptomRollup(record);
  for (let index = 0; index < rows.length; index += 1) {
    const row = rows[index];
    lines.push(
      `SYMPTOM rank=${index + 1} name=${row.name} count=${row.count} ` +
      `severity_sum=${row.severity} minutes=${row.minutes}`
    );
  }
  return lines;
}

module.exports = { symptomRollup, reportAll, reportCondition, SYMPTOM_TOP };
