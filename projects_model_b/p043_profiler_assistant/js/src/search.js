"use strict";

const { byId } = require("./registry");

function renderRow(profile) {
  return `ROW id=${profile.id} cpu=${profile.cpu} mem=${profile.mem} io=${profile.io} calls=${profile.calls}`;
}

function compareMetric(left, right, field) {
  const difference = left.metric(field) - right.metric(field);
  return difference !== 0 ? difference : byId(left, right);
}

function filterRecords(repository, query) {
  const matches = repository.values().filter((profile) =>
    profile.metric(query.field) >= query.min &&
    profile.metric(query.field) <= query.max);
  if (query.sort === "id") {
    matches.sort(byId);
  } else {
    matches.sort((left, right) => compareMetric(left, right, query.sort));
  }
  const total = matches.length;
  const shown = query.top > 0 ? matches.slice(0, query.top) : matches;
  return [`OK FILTER count=${total} shown=${shown.length}`]
    .concat(shown.map(renderRow));
}

function leaderboard(repository, query) {
  const scored = repository.values().map((profile) => ({
    profile, score: profile.metric(query.metric),
  }));
  scored.sort((left, right) => {
    if (left.score !== right.score) return right.score - left.score;
    return byId(left.profile, right.profile);
  });
  const shown = scored.slice(0, query.top);
  const lines = [`OK LEADERBOARD count=${scored.length} shown=${shown.length}`];
  shown.forEach((entry, index) => {
    lines.push(`RANK ${index + 1} id=${entry.profile.id} score=${entry.score}`);
  });
  return lines;
}

module.exports = { filterRecords, leaderboard, renderRow };
