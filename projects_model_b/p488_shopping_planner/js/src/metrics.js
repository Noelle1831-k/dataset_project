"use strict";

const { topValueIds } = require("./search");

function lowerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function reportLines(registry) {
  const rows = registry.list();
  const totals = registry.counters();
  const count = rows.length;
  let average = 0;
  let median = 0;
  let top = "-";
  if (count > 0) {
    let prioritySum = 0;
    for (const item of rows) {
      prioritySum += item.priority;
    }
    average = Math.floor(prioritySum / count);
    median = lowerMedian(rows.map((item) => item.priority));
    top = topValueIds(rows, 3).join(",");
  }
  return [
    `REPORT items=${count} qty=${totals.qty} spend=${totals.spend} value=${totals.value} avgp=${average} medp=${median} top=${top}`,
  ];
}

module.exports = { lowerMedian, reportLines };
