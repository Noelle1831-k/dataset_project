"use strict";

const domain = require("./domain");
const lex = require("./lexer");

function parseLeaderboard(fields) {
  lex.requireFields(fields, ["metric", "top"]);
  lex.rejectUnknown(fields, ["metric", "top", "sport", "min_games"]);
  const metric = fields.metric;
  if (!domain.METRICS.includes(metric)) {
    throw new lex.ProtocolError("ARG", "metric=" + metric);
  }
  const top = lex.parseIntStrict(fields.top, 1, 50, "top");
  let sport = null;
  if (Object.prototype.hasOwnProperty.call(fields, "sport")) {
    sport = fields.sport;
    if (!domain.SPORTS.includes(sport)) {
      throw new lex.ProtocolError("ARG", "sport=" + sport);
    }
  }
  let minGames = 0;
  if (Object.prototype.hasOwnProperty.call(fields, "min_games")) {
    minGames = lex.parseIntStrict(fields.min_games, 0, 1000, "min_games");
  }
  return { metric, top, sport, minGames };
}

function parseReport(fields) {
  if (Object.prototype.hasOwnProperty.call(fields, "id")) {
    lex.rejectUnknown(fields, ["id"]);
    return { kind: "player", id: lex.ident(fields.id, "id", 16) };
  }
  lex.requireFields(fields, ["scope"]);
  lex.rejectUnknown(fields, ["scope", "sport", "min_games"]);
  if (fields.scope !== "summary") {
    throw new lex.ProtocolError("ARG", "scope=" + fields.scope);
  }
  let sport = null;
  if (Object.prototype.hasOwnProperty.call(fields, "sport")) {
    sport = fields.sport;
    if (!domain.SPORTS.includes(sport)) {
      throw new lex.ProtocolError("ARG", "sport=" + sport);
    }
  }
  let minGames = 0;
  if (Object.prototype.hasOwnProperty.call(fields, "min_games")) {
    minGames = lex.parseIntStrict(fields.min_games, 0, 1000, "min_games");
  }
  return { kind: "summary", sport, minGames };
}

function filterPlayers(registry, sport, minGames) {
  const selected = [];
  for (const player of registry.listPlayers()) {
    if (sport !== null && player.sport !== sport) {
      continue;
    }
    if (player.games < minGames) {
      continue;
    }
    selected.push(player);
  }
  return selected;
}

function rankPlayers(players, metricName, top) {
  const ordered = players.slice();
  ordered.sort((left, right) => {
    const difference = domain.playerMetric(right, metricName) -
      domain.playerMetric(left, metricName);
    if (difference !== 0) {
      return difference;
    }
    if (left.playerId < right.playerId) {
      return -1;
    }
    if (left.playerId > right.playerId) {
      return 1;
    }
    return 0;
  });
  return ordered.slice(0, top);
}

module.exports = { parseLeaderboard, parseReport, filterPlayers, rankPlayers };
