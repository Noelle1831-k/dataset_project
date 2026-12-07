"use strict";

function formatState(session, track) {
  if (session === null) {
    return "STATE none";
  }
  const corners = track.corners.length;
  return (
    "STATE car=" + session.car +
    " track=" + session.track +
    " corner=" + session.cornerIndex + "/" + corners +
    " score=" + session.score +
    " combo=" + session.combo +
    " max=" + session.maxCombo +
    " fuel=" + session.fuel + "/" + session.fuelCap +
    " drifts=" + session.drifts
  );
}

function filterRuns(runs, carId) {
  if (carId === null || carId === undefined) {
    return runs.slice();
  }
  const selected = [];
  for (const run of runs) {
    if (run.car === carId) {
      selected.push(run);
    }
  }
  return selected;
}

function collectIds(items, key) {
  const seen = [];
  for (const item of items) {
    const value = item[key];
    if (!seen.includes(value)) {
      seen.push(value);
    }
  }
  return seen;
}

function totalScore(runs) {
  let total = 0;
  for (const run of runs) {
    total += run.score;
  }
  return total;
}

module.exports = { formatState, filterRuns, collectIds, totalScore };
