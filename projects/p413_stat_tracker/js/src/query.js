"use strict";

const { InputError, MAX_METRIC, parse_int, parse_metric } = require("./parser");

function metric_value(player, metric) {
  if (metric === "goals") {
    return player.goals;
  }
  if (metric === "assists") {
    return player.assists;
  }
  if (metric === "saves") {
    return player.saves;
  }
  return player.goals + player.assists + player.saves;
}

function format_player(player) {
  return `PLAYER ${player.id} ${player.name} ${player.goals} ${player.assists} ${player.saves}`;
}

function query_range(store, args) {
  if (args.length !== 3) {
    throw new InputError("ERR SYNTAX");
  }
  const metric = parse_metric(args[0]);
  const low = parse_int(args[1], 0, MAX_METRIC);
  const high = parse_int(args[2], 0, MAX_METRIC);
  if (low > high) {
    throw new InputError("ERR ARG");
  }
  const results = [];
  for (const player of store.all_players()) {
    const value = metric_value(player, metric);
    if (value < low || value > high) {
      continue;
    }
    results.push(format_player(player));
  }
  if (results.length === 0) {
    return ["NONE"];
  }
  return results;
}

module.exports = { metric_value, format_player, query_range };
