"use strict";

const parser = require("./parser");
const history = require("./history");
const { MAX_ITEMS, Territory } = require("./store");

function add(store, tokens) {
  if (tokens.length !== 6) {
    console.log("ERR SYNTAX");
    return;
  }
  const tid = parser.parseInteger(tokens[1]);
  if (tid === null || tid < 1 || tid > 9999) {
    console.log("ERR ARG");
    return;
  }
  if (!parser.validName(tokens[2])) {
    console.log("ERR NAME");
    return;
  }
  const terrain = parser.terrainId(tokens[3]);
  if (terrain < 0 || terrain > 4) {
    console.log("ERR TERRAIN");
    return;
  }
  const power = parser.parseInteger(tokens[4]);
  const loyalty = parser.parseInteger(tokens[5]);
  if (power === null || power < 1 || power > 99999) {
    console.log("ERR ARG");
    return;
  }
  if (loyalty === null || loyalty < 0 || loyalty > 100) {
    console.log("ERR ARG");
    return;
  }
  if (store.find(tid) !== null) {
    console.log("ERR EXISTS");
    return;
  }
  if (store.count() >= MAX_ITEMS) {
    console.log("ERR CAPACITY");
    return;
  }
  history.record(store);
  const item = new Territory(tid, tokens[2], terrain, power, loyalty);
  store.add(item);
  console.log("OK ADD", tid, store.territoryScore(item));
}

function train(store, tokens) {
  if (tokens.length !== 4) {
    console.log("ERR SYNTAX");
    return;
  }
  const tid = parser.parseInteger(tokens[1]);
  const gold = parser.parseNonneg(tokens[2]);
  const food = parser.parseNonneg(tokens[3]);
  if (tid === null || tid < 1 || tid > 9999) {
    console.log("ERR ARG");
    return;
  }
  if (gold === null || gold > 1000000000 || food === null || food > 1000000000) {
    console.log("ERR ARG");
    return;
  }
  if (gold === 0 && food === 0) {
    console.log("ERR ARG");
    return;
  }
  const item = store.find(tid);
  if (item === null) {
    console.log("ERR NOTFOUND");
    return;
  }
  if (gold > store.gold || food > store.food) {
    console.log("ERR RESOURCE");
    return;
  }
  history.record(store);
  store.gold -= gold;
  store.food -= food;
  const gain = Math.floor(gold / 2) + Math.floor(food / 3);
  item.power = Math.min(99999, item.power + gain);
  item.loyalty = Math.min(100, item.loyalty + Math.floor((gold + food) / 25));
  console.log("OK TRAIN", tid, item.power, item.loyalty);
}

function attack(store, tokens) {
  if (tokens.length !== 3) {
    console.log("ERR SYNTAX");
    return;
  }
  const first = parser.parseInteger(tokens[1]);
  const second = parser.parseInteger(tokens[2]);
  if (first === null || second === null || first < 1 || second < 1 ||
      first > 9999 || second > 9999) {
    console.log("ERR ARG");
    return;
  }
  const attacker = store.find(first);
  const defender = store.find(second);
  if (attacker === null || defender === null) {
    console.log("ERR NOTFOUND");
    return;
  }
  if (attacker.tid === defender.tid) {
    console.log("ERR STATE");
    return;
  }
  const atk = attacker.power * 100 + attacker.loyalty * 2 +
    parser.ATTACK_BONUS[attacker.terrain] + Math.floor(store.gold / 10);
  const defense = defender.power * 100 + defender.loyalty * 2 +
    parser.DEFENSE_BONUS[defender.terrain] + Math.floor(store.food / 10);
  if (atk === defense) {
    console.log("OK ATTACK", 0, atk, defense, defender.power, store.gold, store.food);
    return;
  }
  history.record(store);
  let winner = 0;
  let loserPower = 0;
  if (atk > defense) {
    defender.power = Math.max(1, Math.floor(defender.power / 2));
    defender.loyalty = Math.max(0, defender.loyalty - 10);
    attacker.loyalty = Math.min(100, attacker.loyalty + 10);
    store.gold += Math.floor(defender.power / 10);
    winner = attacker.tid;
    loserPower = defender.power;
  } else {
    attacker.power = Math.max(1, Math.floor(attacker.power / 3));
    attacker.loyalty = Math.max(0, attacker.loyalty - 8);
    defender.loyalty = Math.min(100, defender.loyalty + 6);
    store.food += Math.floor(attacker.power / 10);
    winner = defender.tid;
    loserPower = attacker.power;
  }
  console.log("OK ATTACK", winner, atk, defense, loserPower, store.gold, store.food);
}

function raze(store, tokens) {
  if (tokens.length !== 2) {
    console.log("ERR SYNTAX");
    return;
  }
  const tid = parser.parseInteger(tokens[1]);
  if (tid === null || tid < 1 || tid > 9999) {
    console.log("ERR ARG");
    return;
  }
  const item = store.find(tid);
  if (item === null) {
    console.log("ERR NOTFOUND");
    return;
  }
  history.record(store);
  store.remove(tid);
  console.log("OK RAZE", tid, store.count());
}

module.exports = { add, train, attack, raze };
