"use strict";

const {
  parseInteger,
  validId,
  validName,
  validSport,
  validPosition,
} = require("./parser");
const {
  findTeam,
  findPlayer,
  activeRoster,
  teamPower,
  newTeam,
  newPlayer,
  cloneTeam,
  clonePlayer,
} = require("./store");
const { recordAction } = require("./history");

const MAX_TEAMS = 256;
const MAX_PLAYERS = 2048;
const MAX_ROSTER = 12;

function error(code) {
  return "ERR " + code;
}

function cmdInit(state, history, args) {
  if (args.length !== 4) {
    return error("SYNTAX");
  }
  const [teamId, name, sport, rawBudget] = args;
  if (!validId(teamId) || !validName(name) || !validSport(sport)) {
    return error("LIMIT");
  }
  const budget = parseInteger(rawBudget);
  if (budget === null) {
    return error("SYNTAX");
  }
  if (budget < 0) {
    return error("BUDGET");
  }
  if (findTeam(state, teamId) !== null) {
    return error("TEAM_EXISTS");
  }
  if (state.teams.length >= MAX_TEAMS) {
    return error("LIMIT");
  }
  state.teams.push(newTeam(teamId, name, sport, budget));
  recordAction(history, { kind: "INIT", teamId: teamId });
  return "OK INIT " + teamId + " " + budget;
}

function cmdSign(state, history, args) {
  if (args.length !== 6) {
    return error("SYNTAX");
  }
  const [teamId, playerId, name, position, rawSalary, rawRating] = args;
  if (!validId(teamId) || !validId(playerId) || !validName(name)) {
    return error("LIMIT");
  }
  if (!validPosition(position)) {
    return error("VALUE");
  }
  const salary = parseInteger(rawSalary);
  const rating = parseInteger(rawRating);
  if (salary === null || rating === null) {
    return error("SYNTAX");
  }
  if (salary < 0) {
    return error("SALARY");
  }
  if (rating < 1 || rating > 100) {
    return error("RATING");
  }
  const team = findTeam(state, teamId);
  if (team === null) {
    return error("TEAM_NOT_FOUND");
  }
  if (findPlayer(state, playerId) !== null) {
    return error("PLAYER_EXISTS");
  }
  if (team.playerCount >= MAX_ROSTER) {
    return error("CAPACITY");
  }
  if (team.budget < salary) {
    return error("BUDGET");
  }
  if (state.players.length >= MAX_PLAYERS) {
    return error("LIMIT");
  }
  const beforeTeam = cloneTeam(team);
  team.budget -= salary;
  team.playerCount += 1;
  state.players.push(
    newPlayer(playerId, name, teamId, position, salary, rating)
  );
  recordAction(history, {
    kind: "SIGN",
    teamId: teamId,
    team: beforeTeam,
    playerId: playerId,
  });
  return "OK SIGN " + playerId + " " + teamId + " " + rating + " " +
    team.budget;
}

function cmdTrain(state, history, args) {
  if (args.length !== 2) {
    return error("SYNTAX");
  }
  const [playerId, rawUnits] = args;
  if (!validId(playerId)) {
    return error("LIMIT");
  }
  const units = parseInteger(rawUnits);
  if (units === null) {
    return error("SYNTAX");
  }
  if (units < 1 || units > 10) {
    return error("VALUE");
  }
  const player = findPlayer(state, playerId);
  if (player === null) {
    return error("PLAYER_NOT_FOUND");
  }
  const team = findTeam(state, player.teamId);
  if (team === null) {
    return error("TEAM_NOT_FOUND");
  }
  const cost = units * (player.rating + 25) * 10;
  if (team.budget < cost) {
    return error("BUDGET");
  }
  const beforeTeam = cloneTeam(team);
  const beforePlayer = clonePlayer(player);
  const oldRating = player.rating;
  player.rating = Math.min(100, oldRating + units * 2);
  player.training += units;
  team.budget -= cost;
  recordAction(history, {
    kind: "TRAIN",
    teamId: team.id,
    team: beforeTeam,
    playerId: playerId,
    player: beforePlayer,
  });
  return "OK TRAIN " + playerId + " " + oldRating + " " + player.rating +
    " " + team.budget;
}

function cmdRelease(state, history, args) {
  if (args.length !== 1) {
    return error("SYNTAX");
  }
  const playerId = args[0];
  if (!validId(playerId)) {
    return error("LIMIT");
  }
  const player = findPlayer(state, playerId);
  if (player === null) {
    return error("PLAYER_NOT_FOUND");
  }
  const team = findTeam(state, player.teamId);
  if (team === null) {
    return error("TEAM_NOT_FOUND");
  }
  const beforeTeam = cloneTeam(team);
  const beforePlayer = clonePlayer(player);
  const refund = Math.floor(player.salary / 2);
  team.budget += refund;
  if (team.playerCount > 0) {
    team.playerCount -= 1;
  }
  player.active = false;
  recordAction(history, {
    kind: "RELEASE",
    teamId: team.id,
    team: beforeTeam,
    playerId: playerId,
    player: beforePlayer,
  });
  return "OK RELEASE " + playerId + " " + refund + " " + team.budget;
}

function cmdMatch(state, history, args) {
  if (args.length !== 2) {
    return error("SYNTAX");
  }
  const [homeId, awayId] = args;
  if (!validId(homeId) || !validId(awayId)) {
    return error("LIMIT");
  }
  if (homeId === awayId) {
    return error("SAME_TEAM");
  }
  const home = findTeam(state, homeId);
  const away = findTeam(state, awayId);
  if (home === null || away === null) {
    return error("TEAM_NOT_FOUND");
  }
  if (home.sport !== away.sport) {
    return error("SPORT");
  }
  const homeRoster = activeRoster(state, home);
  const awayRoster = activeRoster(state, away);
  if (homeRoster.length === 0 || awayRoster.length === 0) {
    return error("ROSTER");
  }
  const homePower = teamPower(state, home);
  const awayPower = teamPower(state, away);
  const homeGoals = Math.floor((homePower * 3 + 60) / 100);
  const awayGoals = Math.floor((awayPower * 3 + 20) / 100);
  const beforeHome = cloneTeam(home);
  const beforeAway = cloneTeam(away);
  home.gf += homeGoals;
  home.ga += awayGoals;
  away.gf += awayGoals;
  away.ga += homeGoals;
  let result = "DRAW";
  if (homeGoals > awayGoals) {
    home.wins += 1;
    away.losses += 1;
    result = "HOME";
  } else if (homeGoals < awayGoals) {
    away.wins += 1;
    home.losses += 1;
    result = "AWAY";
  } else {
    home.draws += 1;
    away.draws += 1;
  }
  recordAction(history, {
    kind: "MATCH",
    teamAId: homeId,
    teamA: beforeHome,
    teamBId: awayId,
    teamB: beforeAway,
  });
  return "OK MATCH " + homeId + " " + awayId + " " + homeGoals + " " +
    awayGoals + " " + result;
}

module.exports = { cmdInit, cmdSign, cmdTrain, cmdRelease, cmdMatch };
