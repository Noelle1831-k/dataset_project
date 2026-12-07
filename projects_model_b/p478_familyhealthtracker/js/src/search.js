"use strict";

const { healthScore, metricValue } = require("./metrics");

function filterMembers(members, role = null, minimum = 0, maximum = 120) {
  const selected = [];
  for (const member of members) {
    if (role !== null && member.role !== role) {
      continue;
    }
    if (member.age < minimum) {
      continue;
    }
    if (member.age > maximum) {
      continue;
    }
    selected.push(member);
  }
  return selected;
}

function sortKey(member, metric) {
  const value = metricValue(member, metric);
  const descending = ["score", "steps", "logs"].includes(metric);
  return [descending ? -value : value, member.id];
}

function compareKeys(left, right) {
  if (left[0] !== right[0]) {
    return left[0] - right[0];
  }
  if (left[1] < right[1]) {
    return -1;
  }
  if (left[1] > right[1]) {
    return 1;
  }
  return 0;
}

function leaderboard(members, metric, top) {
  const ranked = members.slice().sort((left, right) =>
    compareKeys(sortKey(left, metric), sortKey(right, metric)));
  return ranked.slice(0, top);
}

function nextAppointment(repository, memberId) {
  const rows = repository.appointmentsFor(memberId);
  return rows.length === 0 ? null : rows[0].day;
}

function strongerThan(member, threshold) {
  return healthScore(member) >= threshold && member.logs > 0;
}

module.exports = {
  filterMembers,
  sortKey,
  compareKeys,
  leaderboard,
  nextAppointment,
  strongerThan,
};
