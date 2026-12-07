"use strict";

const { ATK, DEF, getProvince, validId } = require("./store");

function ready(state) {
  return state !== null && state.n > 0;
}

function recruit(state, history, pid, units) {
  if (!ready(state)) {
    return "ERR STATE";
  }
  if (!validId(state, pid)) {
    return "ERR ID";
  }
  const province = getProvince(state, pid);
  if (province.owner !== "P") {
    return "ERR OWN";
  }
  if (units < 1) {
    return "ERR ARG";
  }
  const capacity = 20 + 3 * province.value;
  if (province.garrison + units > capacity) {
    return "ERR CAPACITY";
  }
  const goldCost = units * 3;
  const manpowerCost = units * 2;
  if (state.gold < goldCost) {
    return "ERR GOLD";
  }
  if (state.manpower < manpowerCost) {
    return "ERR MANPOWER";
  }
  history.record(state);
  province.garrison += units;
  state.gold -= goldCost;
  state.manpower -= manpowerCost;
  state.turns += 1;
  return `OK RECRUIT ${pid} ${province.garrison} ${state.gold} ${state.manpower}`;
}

function attack(state, history, sourceId, targetId, units) {
  if (!ready(state)) {
    return "ERR STATE";
  }
  if (!validId(state, sourceId) || !validId(state, targetId)) {
    return "ERR ID";
  }
  if (sourceId === targetId) {
    return "ERR SELF";
  }
  const source = getProvince(state, sourceId);
  const target = getProvince(state, targetId);
  if (source.owner !== "P") {
    return "ERR OWN";
  }
  if (target.owner === "P") {
    return "ERR TARGET";
  }
  if (units < 1 || source.garrison - units < 1) {
    return "ERR TROOPS";
  }
  history.record(state);
  const attackPower = units * ATK[source.terrain] + 5 * source.value;
  const defensePower = target.garrison * DEF[target.terrain] + 30 * target.fort;
  source.garrison -= units;
  state.turns += 1;
  if (attackPower > defensePower) {
    let survivors = units - Math.floor(defensePower / 150);
    if (survivors < 1) {
      survivors = 1;
    }
    target.owner = "P";
    target.garrison = survivors;
    target.fort = 0;
    return `ATTACK WIN ${targetId} ${survivors} ${source.garrison}`;
  }
  let losses = Math.floor(attackPower / 150);
  if (losses < 1) {
    losses = 1;
  }
  target.garrison -= losses;
  if (target.garrison < 1) {
    target.garrison = 1;
  }
  return `ATTACK LOSS ${targetId} ${target.garrison} ${source.garrison}`;
}

function fortify(state, history, pid, points) {
  if (!ready(state)) {
    return "ERR STATE";
  }
  if (!validId(state, pid)) {
    return "ERR ID";
  }
  const province = getProvince(state, pid);
  if (province.owner !== "P") {
    return "ERR OWN";
  }
  if (points < 1) {
    return "ERR ARG";
  }
  if (province.fort + points > 100) {
    return "ERR LIMIT";
  }
  const cost = points * 5;
  if (state.gold < cost) {
    return "ERR GOLD";
  }
  history.record(state);
  province.fort += points;
  state.gold -= cost;
  state.turns += 1;
  return `OK FORTIFY ${pid} ${province.fort} ${state.gold}`;
}

module.exports = { recruit, attack, fortify };
