"use strict";

const SPORTS = Object.freeze(["soccer", "basketball", "hockey"]);
const ROLES = Object.freeze(["forward", "guard", "goalie", "midfielder", "center", "winger"]);
const STAT_KEYS = Object.freeze(["goals", "assists", "saves"]);
const METRICS = Object.freeze(["score", "goals", "assists", "saves"]);
const STAT_MAX = 1000000;

function scoreOf(player) {
  return player.goals * 5 + player.assists * 3 + player.saves * 2;
}

function createPlayer(pid, name, sport, role) {
  return { pid, name, sport, role, goals: 0, assists: 0, saves: 0 };
}

function isValidSport(value) {
  return SPORTS.includes(value);
}

function isValidRole(value) {
  return ROLES.includes(value);
}

function clonePlayer(player) {
  return {
    pid: player.pid, name: player.name, sport: player.sport, role: player.role,
    goals: player.goals, assists: player.assists, saves: player.saves,
  };
}

function metricValue(player, metric) {
  if (metric === "score") {
    return scoreOf(player);
  }
  if (STAT_KEYS.includes(metric)) {
    return player[metric];
  }
  throw new Error("unknown metric");
}

module.exports = {
  SPORTS, ROLES, STAT_KEYS, METRICS, STAT_MAX, scoreOf, createPlayer,
  isValidSport, isValidRole, clonePlayer, metricValue,
};
