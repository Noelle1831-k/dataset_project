"use strict";
// Aggregate business metrics using integer arithmetic only.
const { bookedCount } = require("./store");

function median(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function statsLines(state) {
  const instructors = state.instructors.length;
  const classes = state.classes.length;
  let gross = 0;
  let sessions = 0;
  let students = 0;
  let qualitySum = 0;
  let booked = 0;
  let capacity = 0;
  const revenues = [];
  for (const record of state.classes) {
    gross += record.revenue;
    sessions += record.sessions;
    students += record.students;
    qualitySum += record.qualitySum;
    booked += bookedCount(record);
    capacity += record.capacity;
    revenues.push(record.revenue);
  }
  const average = sessions > 0 ? Math.floor(qualitySum / sessions) : 0;
  const utilization = capacity > 0 ? Math.floor(booked * 10000 / capacity) : 0;
  const profit = gross - state.payroll;
  return [
    "STATS cash=" + String(state.cash) + " instructors=" + String(instructors) +
      " classes=" + String(classes) + " booked=" + String(booked),
    "TOTALS sessions=" + String(sessions) + " students=" + String(students) +
      " gross=" + String(gross) + " payroll=" + String(state.payroll) +
      " profit=" + String(profit),
    "METRICS avg_quality=" + String(average) + " median_revenue=" +
      String(median(revenues)) + " utilization=" + String(utilization),
  ];
}

module.exports = { median, statsLines };
