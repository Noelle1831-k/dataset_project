"use strict";

const parser = require("./parser");
const store = require("./store");

function fail(code) {
  return { ok: false, lines: ["ERR " + code] };
}

function done(lines) {
  return { ok: true, lines };
}

function cmdEvent(state, tokens) {
  if (!parser.arity(tokens, 6)) {
    return fail("BAD_ARGS");
  }
  const eid = tokens[1];
  const title = tokens[2];
  const date = parser.parseInteger(tokens[3], 20000101, 21001231);
  const cap = parser.parseInteger(tokens[4], 1, 500);
  const minutes = parser.parseInteger(tokens[5], 30, 1440);
  if (!parser.isName(eid) || !parser.isName(title)) {
    return fail("BAD_ARGS");
  }
  if (date === null || !parser.datePartsOk(date)) {
    return fail("BAD_ARGS");
  }
  if (cap === null || minutes === null) {
    return fail("BAD_ARGS");
  }
  if (store.findEvent(state, eid) !== null) {
    return fail("DUP_ID");
  }
  if (Object.keys(state.events).length >= store.MAX_EVENTS) {
    return fail("BAD_ARGS");
  }
  state.events[eid] = { id: eid, title, date, capacity: cap, minutes };
  return done(["OK EVENT " + eid]);
}

function cmdPlayer(state, tokens) {
  if (!parser.arity(tokens, 4)) {
    return fail("BAD_ARGS");
  }
  const pid = tokens[1];
  const name = tokens[2];
  const tier = parser.parseInteger(tokens[3], 1, 5);
  if (!parser.isName(pid) || !parser.isName(name) || tier === null) {
    return fail("BAD_ARGS");
  }
  if (store.findPlayer(state, pid) !== null) {
    return fail("DUP_ID");
  }
  if (Object.keys(state.players).length >= store.MAX_PLAYERS) {
    return fail("BAD_ARGS");
  }
  state.players[pid] = { id: pid, name, tier };
  return done(["OK PLAYER " + pid]);
}

function cmdGame(state, tokens) {
  if (!parser.arity(tokens, 7)) {
    return fail("BAD_ARGS");
  }
  const gid = tokens[1];
  const title = tokens[2];
  const minp = parser.parseInteger(tokens[3], 1, 8);
  if (minp === null) {
    return fail("BAD_ARGS");
  }
  const maxp = parser.parseInteger(tokens[4], minp, 12);
  const minutes = parser.parseInteger(tokens[5], 10, 600);
  const complexity = parser.parseInteger(tokens[6], 1, 10);
  if (!parser.isName(gid) || !parser.isName(title)) {
    return fail("BAD_ARGS");
  }
  if (maxp === null || minutes === null || complexity === null) {
    return fail("BAD_ARGS");
  }
  if (store.findGame(state, gid) !== null) {
    return fail("DUP_ID");
  }
  if (Object.keys(state.games).length >= store.MAX_GAMES) {
    return fail("BAD_ARGS");
  }
  state.games[gid] = {
    id: gid,
    title,
    minp,
    maxp,
    minutes,
    complexity,
  };
  return done(["OK GAME " + gid]);
}

function cmdJoin(state, tokens) {
  if (tokens.length !== 3 && tokens.length !== 4) {
    return fail("BAD_ARGS");
  }
  const eid = tokens[1];
  const pid = tokens[2];
  let pref = 0;
  if (tokens.length === 4) {
    pref = parser.parseInteger(tokens[3], 0, 2);
    if (pref === null) {
      return fail("BAD_ARGS");
    }
  }
  const event = store.findEvent(state, eid);
  if (event === null) {
    return fail("NO_EVENT");
  }
  if (store.findPlayer(state, pid) === null) {
    return fail("NO_PLAYER");
  }
  if (store.findAttendee(state, eid, pid) !== null) {
    return fail("ALREADY_JOINED");
  }
  const party = store.partyOf(state, eid).length;
  if (party >= event.capacity) {
    return fail("EVENT_FULL");
  }
  if (state.attendees.length >= store.MAX_ATTENDEES) {
    return fail("BAD_ARGS");
  }
  store.addAttendee(state, eid, pid, pref);
  return done(["OK JOIN " + eid + " " + pid + " " + (party + 1)]);
}

function cmdLeave(state, tokens) {
  if (!parser.arity(tokens, 3)) {
    return fail("BAD_ARGS");
  }
  const eid = tokens[1];
  const pid = tokens[2];
  if (store.findEvent(state, eid) === null) {
    return fail("NO_EVENT");
  }
  if (store.findAttendee(state, eid, pid) === null) {
    return fail("NOT_ATTENDEE");
  }
  store.removeAttendee(state, eid, pid);
  const party = store.partyOf(state, eid).length;
  return done(["OK LEAVE " + eid + " " + pid + " " + party]);
}

function cmdAssign(state, tokens) {
  if (!parser.arity(tokens, 3)) {
    return fail("BAD_ARGS");
  }
  const eid = tokens[1];
  const gid = tokens[2];
  const event = store.findEvent(state, eid);
  if (event === null) {
    return fail("NO_EVENT");
  }
  const game = store.findGame(state, gid);
  if (game === null) {
    return fail("NO_GAME");
  }
  if (store.findSession(state, eid) !== null) {
    return fail("SESSION_EXISTS");
  }
  if (Object.keys(state.sessions).length >= store.MAX_SESSIONS) {
    return fail("BAD_ARGS");
  }
  const party = store.partyOf(state, eid).length;
  if (party < game.minp || party > game.maxp) {
    return fail("GAME_FIT");
  }
  if (game.minutes > event.minutes) {
    return fail("GAME_FIT");
  }
  state.sessions[eid] = { eid, gid };
  return done(["OK ASSIGN " + eid + " " + gid]);
}

module.exports = {
  cmdEvent,
  cmdPlayer,
  cmdGame,
  cmdJoin,
  cmdLeave,
  cmdAssign,
};
