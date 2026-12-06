"use strict";

const { activeRoster, teamPower, teamPoints } = require("./store");

function totalPayroll(roster) {
  let payroll = 0;
  for (const player of roster) {
    payroll += player.salary;
  }
  return payroll;
}

function ratingList(roster) {
  const values = [];
  for (const player of roster) {
    values.push(player.rating);
  }
  return values;
}

function averageRating(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function medianRating(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function maximumRating(values) {
  let best = 0;
  for (const value of values) {
    if (value > best) {
      best = value;
    }
  }
  return best;
}

function winPercentBp(team) {
  const matches = team.wins + team.draws + team.losses;
  if (matches === 0) {
    return 0;
  }
  return Math.floor((team.wins * 10000) / matches);
}

function teamStats(state, team) {
  const roster = activeRoster(state, team);
  const ratings = ratingList(roster);
  return {
    players: roster.length,
    payroll: totalPayroll(roster),
    average: averageRating(ratings),
    median: medianRating(ratings),
    maximum: maximumRating(ratings),
    goalsFor: team.gf,
    goalsAgainst: team.ga,
    winBp: winPercentBp(team),
    power: teamPower(state, team),
    points: teamPoints(team),
  };
}

module.exports = {
  totalPayroll,
  ratingList,
  averageRating,
  medianRating,
  maximumRating,
  winPercentBp,
  teamStats,
};
