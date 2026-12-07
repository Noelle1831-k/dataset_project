"use strict";

const MAX_PLAYERS = 100;
const MAX_RECORDS = 40;

function newStore() {
  return { players: {} };
}

function findPlayer(store, pid) {
  const player = store.players[pid];
  if (player === undefined) {
    return null;
  }
  return player;
}

function addError(store, pid) {
  if (findPlayer(store, pid) !== null) {
    return "ERR DUP_ID";
  }
  if (Object.keys(store.players).length >= MAX_PLAYERS) {
    return "ERR CAPACITY";
  }
  return null;
}

function addPlayer(store, pid, name, team, role) {
  store.players[pid] = {
    id: pid,
    name: name,
    team: team,
    role: role,
    recs: {},
  };
  return store.players[pid];
}

function removePlayer(store, pid) {
  const player = findPlayer(store, pid);
  if (player === null) {
    return null;
  }
  delete store.players[pid];
  return player;
}

function recordError(store, pid, mid) {
  const player = findPlayer(store, pid);
  if (player === null) {
    return "ERR NO_ID";
  }
  if (player.recs[mid] === undefined && Object.keys(player.recs).length >= MAX_RECORDS) {
    return "ERR CAPACITY";
  }
  return null;
}

function putRecord(store, pid, mid, points, minutes, assists) {
  const player = store.players[pid];
  player.recs[mid] = {
    match: mid,
    points: points,
    minutes: minutes,
    assists: assists,
  };
}

function playerIds(store, team) {
  const ids = [];
  const keys = Object.keys(store.players);
  for (let i = 0; i < keys.length; i += 1) {
    const player = store.players[keys[i]];
    if (team !== undefined && team !== null && player.team !== team) {
      continue;
    }
    ids.push(player.id);
  }
  ids.sort((left, right) => left - right);
  return ids;
}

module.exports = {
  MAX_PLAYERS,
  MAX_RECORDS,
  newStore,
  findPlayer,
  addError,
  addPlayer,
  removePlayer,
  recordError,
  putRecord,
  playerIds,
};
