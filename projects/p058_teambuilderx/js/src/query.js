"use strict";

const {
  parseInteger,
  validId,
  validSport,
} = require("./parser");
const {
  findTeam,
  findPlayer,
  activeRoster,
  teamPower,
  teamPoints,
} = require("./store");
const { teamStats } = require("./analytics");
const { compareIds, rankingRows } = require("./ranking");

function comparePlayers(left, right) {
  if (left.rating !== right.rating) {
    return right.rating - left.rating;
  }
  return compareIds(left.id, right.id);
}

function teamLine(state, team) {
  return "TEAM " + team.id + " " + team.name + " " + team.sport + " " +
    team.budget + " " + team.playerCount + " " + team.wins + " " +
    team.draws + " " + team.losses + " " + teamPoints(team) + " " +
    teamPower(state, team);
}

function playerLine(player) {
  return "PLAYER " + player.id + " " + player.name + " " + player.teamId +
    " " + player.position + " " + player.rating + " " + player.salary +
    " " + player.training + " " + player.apps;
}

function queryTeam(state, teamId) {
  if (!validId(teamId)) {
    return "ERR LIMIT";
  }
  const team = findTeam(state, teamId);
  if (team === null) {
    return "ERR TEAM_NOT_FOUND";
  }
  const roster = activeRoster(state, team);
  roster.sort(comparePlayers);
  const lines = [teamLine(state, team)];
  for (const player of roster) {
    lines.push(playerLine(player));
  }
  return lines.join("\n");
}

function queryPlayer(state, playerId) {
  if (!validId(playerId)) {
    return "ERR LIMIT";
  }
  const player = findPlayer(state, playerId);
  if (player === null) {
    return "ERR PLAYER_NOT_FOUND";
  }
  return playerLine(player);
}

function queryStats(state, teamId) {
  if (!validId(teamId)) {
    return "ERR LIMIT";
  }
  const team = findTeam(state, teamId);
  if (team === null) {
    return "ERR TEAM_NOT_FOUND";
  }
  const stats = teamStats(state, team);
  return "STATS " + team.id + " " + stats.players + " " + stats.payroll +
    " " + stats.average + " " + stats.median + " " + stats.maximum + " " +
    stats.goalsFor + " " + stats.goalsAgainst + " " + stats.winBp + " " +
    stats.power;
}

function queryRank(state, sport, rawLimit) {
  if (!validSport(sport)) {
    return "ERR LIMIT";
  }
  const limit = parseInteger(rawLimit);
  if (limit === null) {
    return "ERR SYNTAX";
  }
  if (limit < 1 || limit > 100) {
    return "ERR VALUE";
  }
  const rows = rankingRows(state, sport, limit);
  if (rows.length === 0) {
    return "RANK 0";
  }
  const lines = [];
  for (const row of rows) {
    const team = row.team;
    lines.push("R " + row.position + " " + team.id + " " + row.points + " " +
      team.wins + " " + team.draws + " " + team.losses + " " + row.power);
  }
  return lines.join("\n");
}

function cmdQuery(state, args) {
  if (args.length === 0) {
    return "ERR SYNTAX";
  }
  const kind = args[0];
  if (kind === "TEAM") {
    if (args.length !== 2) {
      return "ERR SYNTAX";
    }
    return queryTeam(state, args[1]);
  }
  if (kind === "PLAYER") {
    if (args.length !== 2) {
      return "ERR SYNTAX";
    }
    return queryPlayer(state, args[1]);
  }
  if (kind === "STATS") {
    if (args.length !== 2) {
      return "ERR SYNTAX";
    }
    return queryStats(state, args[1]);
  }
  if (kind === "RANK") {
    if (args.length !== 3) {
      return "ERR SYNTAX";
    }
    return queryRank(state, args[1], args[2]);
  }
  return "ERR SYNTAX";
}

module.exports = { cmdQuery, teamLine, playerLine };
