"use strict";

const parser = require("./parser");
const store = require("./store");

function resources(kingdom) {
  return ["RES gold=" + kingdom.gold + " food=" + kingdom.food + " wood=" + kingdom.wood];
}

function army(kingdom) {
  return [
    "ARMY infantry=" + kingdom.army.infantry +
    " archer=" + kingdom.army.archer +
    " cavalry=" + kingdom.army.cavalry +
    " total=" + kingdom.armyTotal() +
    " power=" + kingdom.combatPower() +
    " cap=" + kingdom.armyCap() +
    " defense=" + kingdom.wallDefense(),
  ];
}

function buildings(kingdom) {
  return [
    "BUILD farm=" + kingdom.buildings.farm +
    " mine=" + kingdom.buildings.mine +
    " barracks=" + kingdom.buildings.barracks +
    " wall=" + kingdom.buildings.wall,
  ];
}

function state(kingdom) {
  return [
    "STATE gold=" + kingdom.gold + " food=" + kingdom.food + " wood=" + kingdom.wood +
    " tick=" + kingdom.tick +
    " farm=" + kingdom.buildings.farm +
    " mine=" + kingdom.buildings.mine +
    " barracks=" + kingdom.buildings.barracks +
    " wall=" + kingdom.buildings.wall +
    " infantry=" + kingdom.army.infantry +
    " archer=" + kingdom.army.archer +
    " cavalry=" + kingdom.army.cavalry +
    " conquered=" + kingdom.conqueredTotal(),
  ];
}

function target(kingdom, targetId) {
  const found = kingdom.findTarget(targetId);
  if (found === null) {
    return ["ERR ID"];
  }
  const status = found.conquered ? "conquered" : "free";
  return [
    "TARGET id=" + found.id + " name=" + found.name +
    " defense=" + found.defense + " loot=" + found.loot + " status=" + status,
  ];
}

function dispatchQuery(kingdom, parts) {
  if (parts.length === 2) {
    const topic = parts[1].toLowerCase();
    if (topic === "res") {
      return resources(kingdom);
    }
    if (topic === "army") {
      return army(kingdom);
    }
    if (topic === "build") {
      return buildings(kingdom);
    }
    if (topic === "state") {
      return state(kingdom);
    }
    return ["ERR ARG"];
  }
  if (parts.length !== 3) {
    return ["ERR SYNTAX"];
  }
  if (parts[1].toLowerCase() !== "target") {
    return ["ERR ARG"];
  }
  const targetId = parser.parseIntStrict(parts[2], 1, store.TARGET_TABLE.length);
  if (targetId === null) {
    return ["ERR ARG"];
  }
  return target(kingdom, targetId);
}

module.exports = { resources, army, buildings, state, target, dispatchQuery };
