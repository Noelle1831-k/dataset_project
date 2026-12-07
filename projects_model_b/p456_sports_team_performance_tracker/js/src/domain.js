"use strict";

const RESULT_POINTS = { W: 3, D: 1, L: 0 };
const METRIC_NAMES = ["points", "goals", "assists", "shots", "matches", "poss_avg", "acc_bp"];

function createTeam(name, league) {
  return {
    name, league, matches: 0, wins: 0, draws: 0, losses: 0,
    goals: 0, assists: 0, shots: 0, possessionSum: 0, points: 0,
    last: "NONE", history: [],
  };
}

function validResult(value) {
  return Object.prototype.hasOwnProperty.call(RESULT_POINTS, value);
}

function applyMatch(team, goals, assists, shots, possession, result) {
  const oldLast = team.last;
  team.matches += 1;
  team.goals += goals;
  team.assists += assists;
  team.shots += shots;
  team.possessionSum += possession;
  team.points += RESULT_POINTS[result];
  if (result === "W") team.wins += 1;
  else if (result === "D") team.draws += 1;
  else team.losses += 1;
  team.last = result;
  team.history.push(result);
  return oldLast;
}

function undoMatch(team, goals, assists, shots, possession, result, oldLast) {
  team.matches -= 1;
  team.goals -= goals;
  team.assists -= assists;
  team.shots -= shots;
  team.possessionSum -= possession;
  team.points -= RESULT_POINTS[result];
  if (result === "W") team.wins -= 1;
  else if (result === "D") team.draws -= 1;
  else team.losses -= 1;
  if (team.history.length > 0) team.history.pop();
  team.last = oldLast;
}

function metricValue(team, metric) {
  if (metric === "points") return team.points;
  if (metric === "goals") return team.goals;
  if (metric === "assists") return team.assists;
  if (metric === "shots") return team.shots;
  if (metric === "matches") return team.matches;
  if (metric === "poss_avg") return team.matches ? Math.floor(team.possessionSum / team.matches) : 0;
  if (metric === "acc_bp") return team.shots ? Math.floor(team.goals * 10000 / team.shots) : 0;
  return undefined;
}

module.exports = { RESULT_POINTS, METRIC_NAMES, createTeam, validResult, applyMatch, undoMatch, metricValue };
