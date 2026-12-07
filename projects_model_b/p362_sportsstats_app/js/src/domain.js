"use strict";

const lex = require("./lexer");

const SPORTS = ["basketball", "football", "tennis", "running"];
const RESULTS = ["win", "loss", "draw"];
const METRICS = ["impact", "points", "assists", "minutes", "efficiency"];

function createPlayer(playerId, name, sport, team, rating) {
  return {
    playerId,
    name,
    sport,
    team,
    rating,
    games: 0,
    wins: 0,
    draws: 0,
    points: 0,
    assists: 0,
    minutes: 0,
  };
}

function clonePlayer(player) {
  return {
    playerId: player.playerId,
    name: player.name,
    sport: player.sport,
    team: player.team,
    rating: player.rating,
    games: player.games,
    wins: player.wins,
    draws: player.draws,
    points: player.points,
    assists: player.assists,
    minutes: player.minutes,
  };
}

function playerImpact(player) {
  return player.points * 2 + player.assists * 3 + player.wins * 5 + player.rating;
}

function playerEfficiency(player) {
  if (player.minutes <= 0) {
    return 0;
  }
  return Math.floor((player.points + 2 * player.assists + 3 * player.wins) * 100 / player.minutes);
}

function playerMetric(player, metricName) {
  if (metricName === "impact") {
    return playerImpact(player);
  }
  if (metricName === "efficiency") {
    return playerEfficiency(player);
  }
  return player[metricName];
}

function parseSport(fields) {
  const sport = fields.sport;
  if (!SPORTS.includes(sport)) {
    throw new lex.ProtocolError("ARG", "sport=" + sport);
  }
  return sport;
}

function parseRegister(fields) {
  lex.requireFields(fields, ["id", "name", "sport", "team", "rating"]);
  lex.rejectUnknown(fields, ["id", "name", "sport", "team", "rating"]);
  const playerId = lex.ident(fields.id, "id", 16);
  const name = lex.ident(fields.name, "name", 24);
  const team = lex.ident(fields.team, "team", 24);
  const rating = lex.parseIntStrict(fields.rating, 1, 100, "rating");
  return createPlayer(playerId, name, parseSport(fields), team, rating);
}

function parseRecord(fields) {
  lex.requireFields(fields, ["id", "points", "assists", "minutes", "result"]);
  lex.rejectUnknown(fields, ["id", "points", "assists", "minutes", "result"]);
  const result = fields.result;
  if (!RESULTS.includes(result)) {
    throw new lex.ProtocolError("ARG", "result=" + result);
  }
  return {
    id: lex.ident(fields.id, "id", 16),
    points: lex.parseIntStrict(fields.points, 0, 200, "points"),
    assists: lex.parseIntStrict(fields.assists, 0, 100, "assists"),
    minutes: lex.parseIntStrict(fields.minutes, 1, 120, "minutes"),
    result,
  };
}

function parseUpdate(fields) {
  lex.requireFields(fields, ["id"]);
  lex.rejectUnknown(fields, ["id", "name", "team", "rating"]);
  const changes = {};
  if (Object.prototype.hasOwnProperty.call(fields, "name")) {
    changes.name = lex.ident(fields.name, "name", 24);
  }
  if (Object.prototype.hasOwnProperty.call(fields, "team")) {
    changes.team = lex.ident(fields.team, "team", 24);
  }
  if (Object.prototype.hasOwnProperty.call(fields, "rating")) {
    changes.rating = lex.parseIntStrict(fields.rating, 1, 100, "rating");
  }
  if (Object.keys(changes).length === 0) {
    throw new lex.ProtocolError("ARG", "missing=field");
  }
  return { id: lex.ident(fields.id, "id", 16), changes };
}

module.exports = {
  SPORTS,
  RESULTS,
  METRICS,
  createPlayer,
  clonePlayer,
  playerImpact,
  playerEfficiency,
  playerMetric,
  parseSport,
  parseRegister,
  parseRecord,
  parseUpdate,
};
