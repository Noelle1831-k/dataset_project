"use strict";

// Predicate filtering, league ordering and top-K selection.

const domain = require("./domain");

function rankTeams(registry) {
  return registry.listTeams().slice().sort(domain.compareTeams);
}

function filterTeams(registry, minPoints, maxBudget) {
  const rows = rankTeams(registry).filter(
    (team) => team.points >= minPoints && team.budget <= maxBudget
  );
  const lines = [`FILTER count=${rows.length}`];
  for (const team of rows) {
    lines.push(
      `TEAM id=${team.teamId} points=${team.points} gd=${domain.goalDiff(team)} budget=${team.budget}`
    );
  }
  return lines;
}

function leaderboard(registry, limit) {
  const rows = rankTeams(registry).slice(0, Math.min(limit, domain.MAX_TEAMS));
  const lines = [`LEADERBOARD count=${rows.length}`];
  for (let index = 0; index < rows.length; index += 1) {
    const team = rows[index];
    lines.push(
      `RANK pos=${index + 1} id=${team.teamId} points=${team.points} gd=${domain.goalDiff(team)}`
    );
  }
  return lines;
}

function teamPosition(registry, teamId) {
  const rows = rankTeams(registry);
  for (let index = 0; index < rows.length; index += 1) {
    if (rows[index].teamId === teamId) {
      return index + 1;
    }
  }
  return 0;
}

module.exports = { rankTeams, filterTeams, leaderboard, teamPosition };
