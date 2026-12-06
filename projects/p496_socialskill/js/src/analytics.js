"use strict";

function avgOf(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function metFlag(user) {
  if (user.goal > 0 && user.points >= user.goal) {
    return 1;
  }
  return 0;
}

function userLine(user) {
  return "USER " + user.uid +
    " level=" + String(user.level) +
    " attempts=" + String(user.attempts) +
    " points=" + String(user.points) +
    " avg=" + String(avgOf(user.scoreSum, user.attempts)) +
    " best=" + String(user.best) +
    " goal=" + String(user.goal) +
    " met=" + String(metFlag(user));
}

function skillLine(name, attempts, points, scoreSum) {
  return "SKILL " + name +
    " attempts=" + String(attempts) +
    " points=" + String(points) +
    " avg=" + String(avgOf(scoreSum, attempts));
}

function globalStatsLine(state) {
  const points = state.totalPoints();
  return "STATS users=" + String(state.users.length) +
    " exercises=" + String(state.exercises.length) +
    " logs=" + String(state.logs.length) +
    " points=" + String(points) +
    " avg=" + String(avgOf(points, state.logs.length));
}

function rankLine(pos, user, slot) {
  return "RANK " + String(pos) + " " + user.uid +
    " points=" + String(slot.points) +
    " attempts=" + String(slot.attempts) +
    " avg=" + String(avgOf(slot.scoreSum, slot.attempts));
}

module.exports = { avgOf, metFlag, userLine, skillLine, globalStatsLine, rankLine };
