"use strict";

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

function init(game, gold, supplyCap) {
  game.state = store.newState(gold, supplyCap);
  game.undo = [];
  return ["OK INIT " + gold + " " + supplyCap];
}

function recruit(game, unitId, typeToken, countToken) {
  const state = game.state;
  if (!state.inited) {
    return [parser.error("NOT_INIT")];
  }
  if (!parser.validId(unitId)) {
    return [parser.error("BAD_ID")];
  }
  const code = parser.knownType(typeToken);
  if (code === null) {
    return [parser.error("BAD_TYPE")];
  }
  const count = parser.parseNonNegative(countToken);
  if (count === null) {
    return [parser.error("BAD_INT")];
  }
  if (count <= 0 || count > 1000) {
    return [parser.error("BAD_COUNT")];
  }
  if (store.findUnit(state, unitId) >= 0) {
    return [parser.error("DUP_ID")];
  }
  if (state.units.length >= store.UNIT_CAP) {
    return [parser.error("LIMIT")];
  }
  const cost = count * store.UNIT_COST[code];
  if (cost > state.gold) {
    return [parser.error("NO_GOLD")];
  }
  const need = count * store.UNIT_SUP[code];
  if (store.supplyUsed(state) + need > state.cap) {
    return [parser.error("NO_SUPPLY")];
  }
  history.push(game);
  state.gold -= cost;
  state.units.push({ id: unitId, type: code, count, terr: store.HOME });
  return ["OK RECRUIT " + unitId + " " + code + " " + count + " " + state.gold];
}

function deploy(game, unitId, terrName) {
  const state = game.state;
  if (!state.inited) {
    return [parser.error("NOT_INIT")];
  }
  if (!parser.validId(unitId)) {
    return [parser.error("BAD_ID")];
  }
  const index = store.findUnit(state, unitId);
  if (index < 0) {
    return [parser.error("NO_UNIT")];
  }
  const terr = store.findTerr(state, terrName);
  if (terr === null) {
    return [parser.error("NO_TERR")];
  }
  if (!terr.owned) {
    return [parser.error("NO_OWN")];
  }
  const unit = state.units[index];
  if (unit.terr !== terrName) {
    history.push(game);
    unit.terr = terrName;
  }
  return ["OK DEPLOY " + unitId + " " + terrName + " " + store.supplyUsed(state)];
}

function attack(game, unitId, terrName) {
  const state = game.state;
  if (!state.inited) {
    return [parser.error("NOT_INIT")];
  }
  if (!parser.validId(unitId)) {
    return [parser.error("BAD_ID")];
  }
  const index = store.findUnit(state, unitId);
  if (index < 0) {
    return [parser.error("NO_UNIT")];
  }
  const terr = store.findTerr(state, terrName);
  if (terr === null) {
    return [parser.error("NO_TERR")];
  }
  if (terr.owned) {
    return [parser.error("OWN_TERR")];
  }
  const unit = state.units[index];
  const atk = store.UNIT_ATK[unit.type];
  const power = unit.count * atk;
  const defense = terr.defense;
  history.push(game);
  let losses;
  let remaining;
  let verdict;
  if (power > defense) {
    losses = Math.floor((defense + atk - 1) / atk);
    if (losses > unit.count) {
      losses = unit.count;
    }
    remaining = unit.count - losses;
    const gain = Math.floor(defense / 2);
    terr.owned = true;
    terr.defense = 0;
    state.gold += gain;
    verdict = "WIN";
  } else {
    losses = Math.floor((defense - power) / atk) + 1;
    if (losses > unit.count) {
      losses = unit.count;
    }
    remaining = unit.count - losses;
    terr.defense = defense - Math.floor(power / 2);
    verdict = "LOSE";
  }
  if (remaining > 0) {
    unit.count = remaining;
  } else {
    store.removeUnit(state, index);
  }
  return ["OK ATTACK " + unitId + " " + terrName + " " + verdict + " " +
    losses + " " + remaining + " " + state.gold];
}

function disband(game, unitId) {
  const state = game.state;
  if (!state.inited) {
    return [parser.error("NOT_INIT")];
  }
  if (!parser.validId(unitId)) {
    return [parser.error("BAD_ID")];
  }
  const index = store.findUnit(state, unitId);
  if (index < 0) {
    return [parser.error("NO_UNIT")];
  }
  const unit = state.units[index];
  const refund = Math.floor(unit.count * store.UNIT_COST[unit.type] / 4);
  history.push(game);
  state.gold += refund;
  store.removeUnit(state, index);
  return ["OK DISBAND " + unitId + " " + refund + " " + state.gold];
}

module.exports = { init, recruit, deploy, attack, disband };
