"use strict";

const SIDE_ORD = { home: 0, away: 1 };
const TYPE_ORD = { shot: 0, pass: 1, press: 2, foul: 3 };
const VENUES = ["HOME", "AWAY", "NEUTRAL"];
const WEATHERS = ["CLEAR", "RAIN", "WIND"];
const STAT_KEYS = [
  "goals", "shots", "ontarget", "passes", "completed",
  "presses", "turnovers", "fouls", "yellow", "red",
];

function blankStats() {
  const stats = {};
  for (let i = 0; i < STAT_KEYS.length; i += 1) {
    stats[STAT_KEYS[i]] = 0;
  }
  return stats;
}

function createMatch(mid, home, away, venue, weather, seed) {
  return {
    mid, home, away, venue, weather, seed,
    tick: 0,
    score: { home: 0, away: 0 },
    stats: { home: blankStats(), away: blankStats() },
    events: [],
    undos: 0,
  };
}

function snapshot(match) {
  return {
    tick: match.tick,
    score: { home: match.score.home, away: match.score.away },
    stats: {
      home: Object.assign({}, match.stats.home),
      away: Object.assign({}, match.stats.away),
    },
    events: match.events.length,
  };
}

function restore(match, snap) {
  match.tick = snap.tick;
  match.score = { home: snap.score.home, away: snap.score.away };
  match.stats = {
    home: Object.assign({}, snap.stats.home),
    away: Object.assign({}, snap.stats.away),
  };
  match.events.length = snap.events;
  match.undos += 1;
}

function opposing(side) {
  return side === "home" ? "away" : "home";
}

function total(match, side, key) {
  return match.stats[side][key];
}

function points(match, side) {
  return match.score[side];
}

function validVenue(value) {
  return VENUES.indexOf(value) >= 0;
}

function validWeather(value) {
  return WEATHERS.indexOf(value) >= 0;
}

module.exports = {
  SIDE_ORD, TYPE_ORD, VENUES, WEATHERS, STAT_KEYS,
  blankStats, createMatch, snapshot, restore,
  opposing, total, points, validVenue, validWeather,
};
