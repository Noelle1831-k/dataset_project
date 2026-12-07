"use strict";

const { expectArgs } = require("./parser");
const store = require("./store");

function pickTopTeam(state) {
  const killsA = state.team_kills.A;
  const killsB = state.team_kills.B;
  if (killsA > killsB) {
    return "A";
  }
  if (killsB > killsA) {
    return "B";
  }
  const damageA = state.team_damage.A;
  const damageB = state.team_damage.B;
  if (damageA > damageB) {
    return "A";
  }
  if (damageB > damageA) {
    return "B";
  }
  return "NONE";
}

function arenaStats(state, args) {
  expectArgs(args, 0);
  store.requireReady(state);
  const tanks = Object.keys(state.tanks).length;
  let avgHp = 0;
  if (tanks > 0) {
    avgHp = Math.floor(store.teamHpTotal(state) / tanks);
  }
  const totalKills = state.team_kills.A + state.team_kills.B;
  const totalDamage = state.team_damage.A + state.team_damage.B;
  const teamA = `${store.teamAlive(state, "A")}/${state.team_kills.A}/${state.team_damage.A}`;
  const teamB = `${store.teamAlive(state, "B")}/${state.team_kills.B}/${state.team_damage.B}`;
  return `STATS tanks=${tanks} destroyed=${state.destroyed} ` +
    `powerups=${Object.keys(state.powers).length} total_kills=${totalKills} ` +
    `total_damage=${totalDamage} avg_hp=${avgHp} ` +
    `top_team=${pickTopTeam(state)} A=${teamA} B=${teamB}`;
}

module.exports = { pickTopTeam, arenaStats };
