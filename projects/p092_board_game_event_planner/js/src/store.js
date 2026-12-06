"use strict";

const MAX_EVENTS = 64;
const MAX_PLAYERS = 128;
const MAX_GAMES = 128;
const MAX_SESSIONS = 64;
const MAX_ATTENDEES = 512;
const MAX_HISTORY = 64;

function initState() {
  return {
    events: {},
    players: {},
    games: {},
    sessions: {},
    attendees: [],
  };
}

function cloneMap(map) {
  const out = {};
  const keys = Object.keys(map);
  for (let i = 0; i < keys.length; i += 1) {
    out[keys[i]] = Object.assign({}, map[keys[i]]);
  }
  return out;
}

function snapshot(state) {
  const copy = {
    events: cloneMap(state.events),
    players: cloneMap(state.players),
    games: cloneMap(state.games),
    sessions: cloneMap(state.sessions),
    attendees: [],
  };
  for (let i = 0; i < state.attendees.length; i += 1) {
    copy.attendees.push(Object.assign({}, state.attendees[i]));
  }
  return copy;
}

function findEvent(state, eid) {
  return state.events[eid] || null;
}

function findPlayer(state, pid) {
  return state.players[pid] || null;
}

function findGame(state, gid) {
  return state.games[gid] || null;
}

function findSession(state, eid) {
  return state.sessions[eid] || null;
}

function findAttendee(state, eid, pid) {
  for (let i = 0; i < state.attendees.length; i += 1) {
    const row = state.attendees[i];
    if (row.eid === eid && row.pid === pid) {
      return row;
    }
  }
  return null;
}

function addAttendee(state, eid, pid, pref) {
  const row = { eid, pid, pref };
  state.attendees.push(row);
  return row;
}

function removeAttendee(state, eid, pid) {
  const kept = [];
  let found = false;
  for (let i = 0; i < state.attendees.length; i += 1) {
    const row = state.attendees[i];
    if (row.eid === eid && row.pid === pid) {
      found = true;
      continue;
    }
    kept.push(row);
  }
  state.attendees = kept;
  return found;
}

function partyOf(state, eid) {
  const rows = [];
  for (let i = 0; i < state.attendees.length; i += 1) {
    if (state.attendees[i].eid === eid) {
      rows.push(state.attendees[i]);
    }
  }
  return rows;
}

module.exports = {
  MAX_EVENTS,
  MAX_PLAYERS,
  MAX_GAMES,
  MAX_SESSIONS,
  MAX_ATTENDEES,
  MAX_HISTORY,
  initState,
  snapshot,
  findEvent,
  findPlayer,
  findGame,
  findSession,
  findAttendee,
  addAttendee,
  removeAttendee,
  partyOf,
};
