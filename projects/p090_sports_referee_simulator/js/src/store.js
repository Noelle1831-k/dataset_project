"use strict";

const MAX_PLAYERS = 32;
const MAX_PLAYS = 256;
const MAX_FOULS = 256;
const MAX_HISTORY = 512;

const SPORTS = ["SOCCER", "BASKET", "HOCKEY"];

function sportIndex(name) {
  for (let i = 0; i < SPORTS.length; i += 1) {
    if (SPORTS[i] === name) {
      return i;
    }
  }
  return -1;
}

function newMatch() {
  return {
    init: false,
    sport: -1,
    teams: ["", ""],
    score: [0, 0],
    players: [],
    playLog: [],
    plays: 0,
    fouls: 0,
  };
}

function teamIndex(match, name) {
  for (let i = 0; i < 2; i += 1) {
    if (match.teams[i] === name) {
      return i;
    }
  }
  return -1;
}

function findPlayer(match, name) {
  for (let i = 0; i < match.players.length; i += 1) {
    if (match.players[i].name === name) {
      return i;
    }
  }
  return -1;
}

function addPlayer(match, name, team) {
  if (match.players.length >= MAX_PLAYERS) {
    return -1;
  }
  match.players.push({
    name,
    team,
    pts: 0,
    fouls: 0,
    yellow: 0,
    ejected: false,
  });
  return match.players.length - 1;
}

function countEjected(match) {
  let total = 0;
  for (const player of match.players) {
    if (player.ejected) {
      total += 1;
    }
  }
  return total;
}

function playPoints(match) {
  let total = 0;
  for (const value of match.playLog) {
    total += value;
  }
  return total;
}

function sportName(match) {
  if (match.sport < 0 || match.sport >= SPORTS.length) {
    return "";
  }
  return SPORTS[match.sport];
}

module.exports = {
  MAX_PLAYERS,
  MAX_PLAYS,
  MAX_FOULS,
  MAX_HISTORY,
  SPORTS,
  sportIndex,
  newMatch,
  teamIndex,
  findPlayer,
  addPlayer,
  countEjected,
  playPoints,
  sportName,
};
