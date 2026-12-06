"use strict";

function teamKey(team) {
  return [-team.points, -team.goalDiff(), -team.gf, team.teamId];
}

function playerKey(player) {
  return [-player.rating, player.salary, player.playerId];
}

function compareTeams(left, right) {
  const a = teamKey(left);
  const b = teamKey(right);
  for (let i = 0; i < a.length; i += 1) {
    if (a[i] !== b[i]) {
      return a[i] - b[i];
    }
  }
  return 0;
}

function comparePlayers(left, right) {
  const a = playerKey(left);
  const b = playerKey(right);
  for (let i = 0; i < a.length; i += 1) {
    if (a[i] !== b[i]) {
      return a[i] - b[i];
    }
  }
  return 0;
}

function rankTeams(state) {
  return Array.from(state.teams.values()).sort(compareTeams);
}

function rankPlayers(state, limit) {
  if (limit < 0) {
    return [];
  }
  return Array.from(state.players.values()).sort(comparePlayers).slice(0, limit);
}

function leader(state) {
  const clubs = rankTeams(state);
  return clubs.length > 0 ? clubs[0] : null;
}

module.exports = { teamKey, playerKey, compareTeams, comparePlayers, rankTeams, rankPlayers, leader };
