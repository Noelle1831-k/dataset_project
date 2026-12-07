"use strict";

const { InputError, MAX_ID, parse_int, parse_metric } = require("./parser");
const { metric_value } = require("./query");

function rank_players(store, args) {
  if (args.length !== 2) {
    throw new InputError("ERR SYNTAX");
  }
  const metric = parse_metric(args[0]);
  const limit = parse_int(args[1], 1, MAX_ID);
  const roster = store.all_players();
  if (roster.length === 0) {
    return ["NONE"];
  }
  const decorated = roster.map((player) => ({
    value: metric_value(player, metric),
    player
  }));
  decorated.sort((left, right) => {
    if (left.value !== right.value) {
      return right.value - left.value;
    }
    return left.player.id - right.player.id;
  });
  const lines = [];
  let position = 1;
  while (position <= limit && position <= decorated.length) {
    const entry = decorated[position - 1];
    lines.push(`RANK ${position} ${entry.player.id} ${entry.player.name} ${entry.value}`);
    position += 1;
  }
  return lines;
}

module.exports = { rank_players };
