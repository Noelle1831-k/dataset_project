"use strict";

const HOME = 0;
const AWAY = 1;

function newState() {
  return {
    active: false,
    home: "",
    away: "",
    period: 0,
    seq: 0,
    tick: 0,
    undone: 0,
    events: [],
  };
}

function activate(state, home, away, period) {
  state.active = true;
  state.home = home;
  state.away = away;
  state.period = period;
  state.seq = 0;
  state.tick = 0;
  state.undone = 0;
  state.events = [];
}

function teamName(state, side) {
  if (side === HOME) {
    return state.home;
  }
  return state.away;
}

function sideForName(state, name) {
  if (!state.active) {
    return -1;
  }
  const folded = name.toUpperCase();
  if (folded === state.home.toUpperCase()) {
    return HOME;
  }
  if (folded === state.away.toUpperCase()) {
    return AWAY;
  }
  return -1;
}

function renameTeam(state, side, name) {
  if (side === HOME) {
    state.home = name;
  } else {
    state.away = name;
  }
}

function appendEvent(state, side, points, tick) {
  state.seq += 1;
  const event = { seq: state.seq, side: side, points: points, tick: tick };
  state.events.push(event);
  state.tick = tick;
  return event;
}

function undoEvents(state, count) {
  let removed = 0;
  while (removed < count && state.events.length > 0) {
    state.events.pop();
    removed += 1;
  }
  state.undone += removed;
  if (state.events.length > 0) {
    state.tick = state.events[state.events.length - 1].tick;
  } else {
    state.tick = 0;
  }
  return removed;
}

function teamScore(state, side) {
  let total = 0;
  for (const event of state.events) {
    if (event.side === side) {
      total += event.points;
    }
  }
  return total;
}

function teamEvents(state, side) {
  let count = 0;
  for (const event of state.events) {
    if (event.side === side) {
      count += 1;
    }
  }
  return count;
}

function lastEvent(state) {
  if (state.events.length === 0) {
    return null;
  }
  return state.events[state.events.length - 1];
}

function totalPoints(state) {
  let total = 0;
  for (const event of state.events) {
    total += event.points;
  }
  return total;
}

function scoreTable(state) {
  const rows = [];
  for (const side of [HOME, AWAY]) {
    rows.push([teamName(state, side), teamScore(state, side), teamEvents(state, side)]);
  }
  return rows;
}

module.exports = {
  HOME,
  AWAY,
  newState,
  activate,
  teamName,
  sideForName,
  renameTeam,
  appendEvent,
  undoEvents,
  teamScore,
  teamEvents,
  lastEvent,
  totalPoints,
  scoreTable,
};
