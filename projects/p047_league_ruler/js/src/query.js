"use strict";

const { rankPlayers, rankTeams } = require("./ranking");
const { getTeam } = require("./store");

function queryTeam(state, teamId) {
  const team = getTeam(state, teamId);
  if (!team) {
    return null;
  }
  return [
    `TEAM id=${team.teamId} name=${team.name} market=${team.market} ` +
    `fanbase=${team.fanbase} played=${team.played} won=${team.won} ` +
    `drawn=${team.drawn} lost=${team.lost} gf=${team.gf} ga=${team.ga} ` +
    `gd=${team.goalDiff()} points=${team.points}`
  ];
}

function queryPlayers(state, teamId, role) {
  const rows = [];
  for (const player of state.players.values()) {
    if (teamId !== null && player.teamId !== teamId) {
      continue;
    }
    if (role !== null && player.role !== role) {
      continue;
    }
    rows.push(player);
  }
  rows.sort((left, right) => left.playerId - right.playerId);
  const lines = [`COUNT ${rows.length}`];
  for (const player of rows) {
    lines.push(
      `PLAYER id=${player.playerId} team=${player.teamId} name=${player.name} ` +
      `role=${player.role} rating=${player.rating} salary=${player.salary}`
    );
  }
  return lines;
}

function queryStandings(state) {
  const rows = rankTeams(state);
  const lines = [`STANDINGS ${rows.length}`];
  rows.forEach((team, index) => {
    lines.push(
      `ROW rank=${index + 1} team=${team.teamId} name=${team.name} ` +
      `played=${team.played} points=${team.points} gd=${team.goalDiff()} gf=${team.gf}`
    );
  });
  return lines;
}

function queryTop(state, limit) {
  const chosen = rankPlayers(state, limit);
  const lines = [`TOP ${chosen.length}`];
  chosen.forEach((player, index) => {
    lines.push(
      `RANK ${index + 1} id=${player.playerId} name=${player.name} ` +
      `team=${player.teamId} rating=${player.rating} salary=${player.salary}`
    );
  });
  return lines;
}

module.exports = { queryTeam, queryPlayers, queryStandings, queryTop };
