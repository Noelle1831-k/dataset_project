"use strict";

// Aggregate statistical rollups and canonical report rendering.

const { fail } = require("./lexer");
const search = require("./search");

function medianPoints(teams) {
  const values = teams.map((team) => team.points).sort((left, right) => left - right);
  const count = values.length;
  if (count === 0) {
    return 0;
  }
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function leagueReport(registry) {
  const teams = registry.listTeams();
  const count = teams.length;
  let totalRating = 0;
  for (const team of teams) {
    totalRating += team.rating;
  }
  const avgRating = count === 0 ? 0 : Math.floor(totalRating / count);
  const ranked = search.rankTeams(registry);
  const leader = ranked.length === 0 ? "NONE" : ranked[0].teamId;
  const maxPoints = ranked.length === 0 ? 0 : ranked[0].points;
  return `REPORT teams=${count} contracts=${registry.contractCount()} matches=${registry.getMatches()} goals=${registry.getGoals()} avg_rating=${avgRating} median_points=${medianPoints(teams)} leader=${leader} max_points=${maxPoints}`;
}

function teamReport(registry, teamId) {
  const team = registry.getTeam(teamId);
  if (team === null) {
    fail("NOT_FOUND");
  }
  const lines = [
    `TEAM id=${team.teamId} name=${team.name} budget=${team.budget} rating=${team.rating} played=${team.played} wins=${team.wins} draws=${team.draws} losses=${team.losses} gf=${team.goalsFor} ga=${team.goalsAgainst} gd=${team.goalsFor - team.goalsAgainst} points=${team.points} pos=${search.teamPosition(registry, teamId)} players=${team.players} payroll=${team.payroll}`,
  ];
  for (const contract of registry.contractsForTeam(teamId)) {
    lines.push(
      `PLAYER name=${contract.playerId} salary=${contract.salary} impact=${contract.impact}`
    );
  }
  return lines;
}

module.exports = { medianPoints, leagueReport, teamReport };
