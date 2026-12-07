"use strict";

const { InputError } = require("./parser");

function totals(store) {
  let goals = 0;
  let assists = 0;
  let saves = 0;
  for (const player of store.all_players()) {
    goals += player.goals;
    assists += player.assists;
    saves += player.saves;
  }
  const points = goals + assists + saves;
  return { goals, assists, saves, points };
}

function format_stats(store, args) {
  if (args.length !== 0) {
    throw new InputError("ERR SYNTAX");
  }
  const count = store.count();
  const aggregate = totals(store);
  if (count === 0) {
    return ["STATS 0 0 0 0 0 0 0 0 0"];
  }
  const avg_goals = Math.floor(aggregate.goals / count);
  const avg_assists = Math.floor(aggregate.assists / count);
  const avg_saves = Math.floor(aggregate.saves / count);
  const avg_points = Math.floor(aggregate.points / count);
  return [`STATS ${count} ${aggregate.goals} ${aggregate.assists} ` +
    `${aggregate.saves} ${aggregate.points} ${avg_goals} ${avg_assists} ` +
    `${avg_saves} ${avg_points}`];
}

module.exports = { totals, format_stats };
