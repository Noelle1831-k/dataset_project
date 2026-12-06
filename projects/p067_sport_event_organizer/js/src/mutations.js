const { MAX_EVENTS, MAX_TEAMS } = require("./store");

function addEvent(state, eventId, sport, date, location, capacity) {
  if (state.get(eventId) !== null) {
    return "DUP";
  }
  if (state.events.length >= MAX_EVENTS) {
    return "CAPACITY";
  }
  state.add(eventId, sport, date, location, capacity);
  return null;
}

function registerTeam(state, eventId, teamId, players) {
  const event = state.get(eventId);
  if (event === null) {
    return "NOT_FOUND";
  }
  if (event.played) {
    return "STATE";
  }
  if (state.teamIndex(event, teamId) >= 0) {
    return "DUP";
  }
  if (event.teamIds.length >= MAX_TEAMS) {
    return "CAPACITY";
  }
  if (event.totalPlayers + players > event.capacity) {
    return "CAPACITY";
  }
  state.addTeam(event, teamId, players);
  return null;
}

function assignReferee(state, eventId, referee) {
  const event = state.get(eventId);
  if (event === null) {
    return "NOT_FOUND";
  }
  if (event.played) {
    return "STATE";
  }
  if (event.referee !== "") {
    return "CONFLICT";
  }
  event.referee = referee;
  return null;
}

function recordResult(state, eventId, homeScore, awayScore) {
  const event = state.get(eventId);
  if (event === null) {
    return "NOT_FOUND";
  }
  if (event.played) {
    return "STATE";
  }
  if (event.teamIds.length < 2 || event.referee === "") {
    return "STATE";
  }
  event.played = 1;
  event.homeScore = homeScore;
  event.awayScore = awayScore;
  return null;
}

function removeEvent(state, eventId) {
  const event = state.get(eventId);
  if (event === null) {
    return { code: "NOT_FOUND", snapshot: null };
  }
  const snapshot = { ...event, teamIds: event.teamIds.slice() };
  state.remove(eventId);
  return { code: null, snapshot };
}

module.exports = { addEvent, registerTeam, assignReferee, recordResult, removeEvent };
