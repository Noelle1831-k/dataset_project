"use strict";

const parser = require("./parser");
const store = require("./store");

function cmdStats(state, tokens) {
  if (!parser.arity(tokens, 1)) {
    return ["ERR ARG"];
  }
  const players = state.players;
  const count = players.length;
  let skillTotal = 0;
  let fatigueTotal = 0;
  let skillMax = 0;
  for (const player of players) {
    skillTotal += player.skill;
    fatigueTotal += player.fatigue;
    if (player.skill > skillMax) {
      skillMax = player.skill;
    }
  }
  let skillAvg = 0;
  let fatigueAvg = 0;
  if (count > 0) {
    skillAvg = Math.floor(skillTotal / count);
    fatigueAvg = Math.floor(fatigueTotal / count);
  }
  const lines = [
    "STATS tick=" +
      state.tick +
      " budget=" +
      state.budget +
      " players=" +
      count +
      " points=" +
      state.points,
    "STATS skill total=" +
      skillTotal +
      " avg=" +
      skillAvg +
      " max=" +
      skillMax +
      " power=" +
      store.teamPower(state) +
      " fatigue_avg=" +
      fatigueAvg,
    "STATS roles gk=" +
      store.roleCount(state, "gk") +
      " def=" +
      store.roleCount(state, "def") +
      " mid=" +
      store.roleCount(state, "mid") +
      " fwd=" +
      store.roleCount(state, "fwd"),
  ];
  lines.push("END STATS");
  return lines;
}

module.exports = { cmdStats };
