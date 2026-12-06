"use strict";

const parser = require("./parser");
const storeModule = require("./store");
const historyModule = require("./history");


function windowFrom(toks, at) {
  const start = parser.parseInteger(toks[at]);
  const end = parser.parseInteger(toks[at + 1]);
  if (!parser.inRange(start, 0, parser.CLOCK_MAX - 1)
      || !parser.inRange(end, 1, parser.CLOCK_MAX)) {
    return { window: null, error: "ERR BAD_ARG" };
  }
  if (start >= end) {
    return { window: null, error: "ERR BAD_WINDOW" };
  }
  return { window: [start, end], error: "" };
}


function applyAdd(store, history, toks) {
  if (toks.length !== 6) {
    return "ERR BAD_ARG";
  }
  const pid = toks[1];
  if (!parser.validId(pid)) {
    return "ERR BAD_ID";
  }
  const sport = parser.normalizeSport(toks[2]);
  if (!parser.validSport(sport)) {
    return "ERR BAD_SPORT";
  }
  const skill = parser.parseInteger(toks[3]);
  if (!parser.inRange(skill, parser.SKILL_LOW, parser.SKILL_HIGH)) {
    return "ERR BAD_ARG";
  }
  const checked = windowFrom(toks, 4);
  if (checked.window === null) {
    return checked.error;
  }
  if (store.find(pid) !== null) {
    return "ERR DUP_ID";
  }
  const player = store.addPlayer(pid, sport, skill, checked.window[0], checked.window[1]);
  if (player === null) {
    return "ERR CAPACITY";
  }
  history.push(historyModule.makeAdd(pid));
  return "OK ADDED " + pid;
}


function applyUpdate(store, history, toks) {
  if (toks.length < 4) {
    return "ERR BAD_ARG";
  }
  const pid = toks[1];
  const player = store.find(pid);
  if (player === null) {
    if (!parser.validId(pid)) {
      return "ERR BAD_ID";
    }
    return "ERR NO_ID";
  }
  const field = toks[2].toLowerCase();
  let entry = null;
  if (field === "skill") {
    if (toks.length !== 4) {
      return "ERR BAD_ARG";
    }
    const value = parser.parseInteger(toks[3]);
    if (!parser.inRange(value, parser.SKILL_LOW, parser.SKILL_HIGH)) {
      return "ERR BAD_ARG";
    }
    entry = historyModule.makeUpdate(pid, "skill", player.skill, "", 0, 0);
    player.skill = value;
  } else if (field === "sport") {
    if (toks.length !== 4) {
      return "ERR BAD_ARG";
    }
    const sport = parser.normalizeSport(toks[3]);
    if (!parser.validSport(sport)) {
      return "ERR BAD_SPORT";
    }
    entry = historyModule.makeUpdate(pid, "sport", 0, player.sport, 0, 0);
    player.sport = sport;
  } else if (field === "window") {
    if (toks.length !== 5) {
      return "ERR BAD_ARG";
    }
    const checked = windowFrom(toks, 3);
    if (checked.window === null) {
      return checked.error;
    }
    entry = historyModule.makeUpdate(pid, "window", 0, "", player.start, player.end);
    player.start = checked.window[0];
    player.end = checked.window[1];
  } else {
    return "ERR BAD_FIELD";
  }
  history.push(entry);
  return "OK UPDATED " + pid + " " + field;
}


function applyDelete(store, history, toks) {
  if (toks.length !== 2) {
    return "ERR BAD_ARG";
  }
  const pid = toks[1];
  if (!parser.validId(pid)) {
    return "ERR BAD_ID";
  }
  const player = store.find(pid);
  if (player === null) {
    return "ERR NO_ID";
  }
  history.push(historyModule.makeDelete(player));
  const cancelled = store.removePlayer(pid);
  return "OK DELETED " + pid + " " + cancelled;
}


function applyBook(store, history, toks) {
  if (toks.length !== 5) {
    return "ERR BAD_ARG";
  }
  const first = toks[1];
  const second = toks[2];
  if (!parser.validId(first) || !parser.validId(second)) {
    return "ERR BAD_ID";
  }
  if (first === second) {
    return "ERR SAME_ID";
  }
  const checked = windowFrom(toks, 3);
  if (checked.window === null) {
    return checked.error;
  }
  const start = checked.window[0];
  const end = checked.window[1];
  const playerA = store.find(first);
  if (playerA === null) {
    return "ERR NO_ID";
  }
  const playerB = store.find(second);
  if (playerB === null) {
    return "ERR NO_ID";
  }
  if (playerA.sport !== playerB.sport) {
    return "ERR SPORT_MISMATCH";
  }
  if (!playerA.covers(start, end) || !playerB.covers(start, end)) {
    return "ERR AVAILABILITY";
  }
  for (let i = 0; i < store.sessions.length; i += 1) {
    const session = store.sessions[i];
    if (!session.touches(first) && !session.touches(second)) {
      continue;
    }
    if (session.clashes(start, end)) {
      return "ERR CONFLICT";
    }
  }
  if (store.sessions.length >= storeModule.MAX_SESSIONS) {
    return "ERR CAPACITY";
  }
  const sid = store.addSession(first, second, start, end);
  if (sid < 0) {
    return "ERR CAPACITY";
  }
  playerA.games += 1;
  playerB.games += 1;
  history.push(historyModule.makeBook(sid, first, second));
  return "OK BOOKED " + sid;
}


module.exports = { windowFrom, applyAdd, applyUpdate, applyDelete, applyBook };
