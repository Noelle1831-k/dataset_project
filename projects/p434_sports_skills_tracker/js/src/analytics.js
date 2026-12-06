"use strict";

const { bestId } = require("./ranking");

function medianPoints(skills) {
  if (skills.length === 0) {
    return 0;
  }
  const values = [];
  for (let i = 0; i < skills.length; i += 1) {
    values.push(skills[i].totalPoints);
  }
  values.sort((left, right) => left - right);
  return values[Math.floor((values.length - 1) / 2)];
}

function statsLine(store) {
  const n = store.skills.length;
  let active = 0;
  let points = 0;
  let reps = 0;
  for (let i = 0; i < store.skills.length; i += 1) {
    const skill = store.skills[i];
    if (skill.status === 0) {
      active += 1;
    }
    points += skill.totalPoints;
    reps += skill.totalReps;
  }
  let avg = 0;
  if (n > 0) {
    avg = Math.floor(points / n);
  }
  const median = medianPoints(store.skills);
  const top = bestId(store);
  return (
    "STATS n=" +
    n +
    " active=" +
    active +
    " points=" +
    points +
    " reps=" +
    reps +
    " avg=" +
    avg +
    " median=" +
    median +
    " top=" +
    top
  );
}

module.exports = { medianPoints, statsLine };
