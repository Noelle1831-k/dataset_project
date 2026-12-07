"use strict";

const {
  ROLES, ORDERS, SORTS, requireChoice, requireRange,
} = require("./domain");
const { decodeInt, ProtocolError } = require("./lexer");
const { filterPlayers, sortPlayers, topPlayers } = require("./search");

function summaryValues(players) {
  if (players.length === 0) {
    return { count: 0, wage: 0, avgRating: 0, median: 0,
      high: 0, low: 0, avgForm: 0 };
  }
  let totalRating = 0;
  let totalForm = 0;
  let totalWage = 0;
  const ratings = [];
  for (const player of players) {
    totalRating += player.rating;
    totalForm += player.form;
    totalWage += player.wage;
    ratings.push(player.rating);
  }
  const count = players.length;
  ratings.sort((left, right) => left - right);
  const middle = Math.floor(count / 2);
  const median = count % 2 === 1
    ? ratings[middle]
    : Math.floor((ratings[middle - 1] + ratings[middle]) / 2);
  return {
    count,
    wage: totalWage,
    avgRating: Math.floor(totalRating / count),
    median,
    high: ratings[count - 1],
    low: ratings[0],
    avgForm: Math.floor(totalForm / count),
  };
}

function readInteger(cmd, key, fallback) {
  const text = cmd.get(key);
  if (text === undefined) {
    if (fallback === undefined) {
      throw new ProtocolError("BAD_ARG");
    }
    return fallback;
  }
  const value = decodeInt(text);
  if (value === null) {
    throw new ProtocolError("BAD_ARG");
  }
  return value;
}

function buildSummary(state, cmd) {
  cmd.only(["scope"]);
  const stats = summaryValues(Array.from(state.players.values()));
  return [`OK REPORT scope=summary players=${stats.count} wage=${stats.wage} avg_rating=${stats.avgRating} median_rating=${stats.median} max_rating=${stats.high} min_rating=${stats.low} avg_form=${stats.avgForm} points=${state.points} tick=${state.tick} wins=${state.wins} draws=${state.draws} losses=${state.losses} budget=${state.budget}`];
}

function buildSquad(state, cmd) {
  cmd.only(["scope", "role", "min_rating", "sort", "order", "limit"]);
  let role;
  if (cmd.get("role") !== undefined) {
    role = requireChoice(cmd.get("role"), ROLES);
  }
  let minimum = 0;
  if (cmd.get("min_rating") !== undefined) {
    minimum = requireRange(readInteger(cmd, "min_rating"), 0, 100);
  }
  const sortField = cmd.get("sort", "id").toLowerCase();
  if (!SORTS.includes(sortField)) {
    throw new ProtocolError("BAD_ARG");
  }
  const order = cmd.get("order", "asc").toLowerCase();
  if (!ORDERS.includes(order)) {
    throw new ProtocolError("BAD_ARG");
  }
  const limit = requireRange(readInteger(cmd, "limit", 50), 1, 50);
  const players = Array.from(state.players.values());
  const selected = sortPlayers(
    filterPlayers(players, role, minimum), sortField, order,
  ).slice(0, limit);
  const lines = [`OK REPORT scope=squad count=${selected.length}`];
  for (const player of selected) {
    lines.push(`PLAYER id=${player.id} role=${player.role} rating=${player.rating} form=${player.form} wage=${player.wage}`);
  }
  return lines;
}

function buildLeaders(state, cmd) {
  cmd.only(["scope", "limit"]);
  const limit = requireRange(readInteger(cmd, "limit", 3), 1, 20);
  const players = Array.from(state.players.values());
  if (players.length === 0) {
    throw new ProtocolError("EMPTY");
  }
  const chosen = topPlayers(players, limit);
  const lines = [`OK REPORT scope=leaders count=${chosen.length}`];
  chosen.forEach((player, index) => {
    lines.push(`RANK rank=${index + 1} id=${player.id} rating=${player.rating} form=${player.form}`);
  });
  return lines;
}

function buildReport(state, cmd) {
  cmd.require(["scope"]);
  const scope = cmd.get("scope").toUpperCase();
  if (scope === "SUMMARY") {
    return buildSummary(state, cmd);
  }
  if (scope === "SQUAD") {
    return buildSquad(state, cmd);
  }
  if (scope === "LEADERS") {
    return buildLeaders(state, cmd);
  }
  throw new ProtocolError("BAD_ARG");
}

module.exports = { summaryValues, buildReport };
