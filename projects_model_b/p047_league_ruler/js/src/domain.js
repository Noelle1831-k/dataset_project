"use strict";

// League entity constants, factories and deterministic rule calculations.

const MAX_TEAMS = 24;
const MAX_PLAYERS_PER_TEAM = 8;
const MAX_PLAYERS = 192;
const MAX_RATING = 1000;
const MAX_GOALS = 30;
const MAX_MATCHES = 800;
const MAX_STEPS = 500;
const WIN_POINTS = 3;
const DRAW_POINTS = 1;

function createTeam(teamId, name, budget, rating) {
  return {
    teamId,
    name,
    budget,
    rating,
    played: 0,
    wins: 0,
    draws: 0,
    losses: 0,
    goalsFor: 0,
    goalsAgainst: 0,
    points: 0,
    payroll: 0,
    players: 0,
  };
}

function createContract(playerId, teamId, salary, impact) {
  return { playerId, teamId, salary, impact };
}

function goalDiff(team) {
  return team.goalsFor - team.goalsAgainst;
}

function outcome(homeGoals, awayGoals) {
  if (homeGoals > awayGoals) {
    return "HOME";
  }
  if (awayGoals > homeGoals) {
    return "AWAY";
  }
  return "DRAW";
}

function matchIncome(homeGoals, awayGoals, result) {
  const total = homeGoals + awayGoals;
  const homePrize = result === "HOME" ? 2000 : (result === "DRAW" ? 1000 : 0);
  const awayPrize = result === "AWAY" ? 2000 : (result === "DRAW" ? 1000 : 0);
  return [500 + total * 100 + homePrize, 300 + total * 50 + awayPrize];
}

function recordScore(team, goalsFor, goalsAgainst) {
  team.played += 1;
  team.goalsFor += goalsFor;
  team.goalsAgainst += goalsAgainst;
  if (goalsFor > goalsAgainst) {
    team.wins += 1;
    team.points += WIN_POINTS;
  } else if (goalsFor === goalsAgainst) {
    team.draws += 1;
    team.points += DRAW_POINTS;
  } else {
    team.losses += 1;
  }
}

function applyContract(team, contract) {
  team.budget -= contract.salary;
  team.payroll += contract.salary;
  team.players += 1;
  team.rating = Math.min(MAX_RATING, team.rating + contract.impact);
}

function compareTeams(left, right) {
  if (left.points !== right.points) {
    return right.points - left.points;
  }
  if (goalDiff(left) !== goalDiff(right)) {
    return goalDiff(right) - goalDiff(left);
  }
  if (left.goalsFor !== right.goalsFor) {
    return right.goalsFor - left.goalsFor;
  }
  if (left.teamId === right.teamId) {
    return 0;
  }
  return left.teamId < right.teamId ? -1 : 1;
}

module.exports = {
  MAX_TEAMS,
  MAX_PLAYERS_PER_TEAM,
  MAX_PLAYERS,
  MAX_RATING,
  MAX_GOALS,
  MAX_MATCHES,
  MAX_STEPS,
  createTeam,
  createContract,
  goalDiff,
  outcome,
  matchIncome,
  recordScore,
  applyContract,
  compareTeams,
};
