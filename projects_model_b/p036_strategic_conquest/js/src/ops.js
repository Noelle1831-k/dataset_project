"use strict";

const { attackPower, defensePower, validIdentifier, NEUTRAL } = require("./domain");
const { parseInteger } = require("./lexer");

function createOperations(registry, journal) {
  function initialize(countRaw) {
    if (registry.initialized) return { error: "ERR STATE", payload: null };
    const decoded = parseInteger(countRaw, 2, 12);
    if (decoded.error) return { error: decoded.error, payload: null };
    journal.clear();
    journal.record("init", registry);
    registry.createWorld(decoded.value);
    return { error: null, payload: { provinces: decoded.value, turn: 0 } };
  }

  function register(aid, owner, strengthRaw) {
    if (!registry.initialized) return { error: "ERR STATE", payload: null };
    if (!validIdentifier(aid) || !validIdentifier(owner) || owner === NEUTRAL) {
      return { error: "ERR ARG", payload: null };
    }
    const decoded = parseInteger(strengthRaw, 1, 999);
    if (decoded.error) return { error: decoded.error, payload: null };
    if (registry.getArmy(aid)) return { error: "ERR EXISTS", payload: null };
    journal.record("register", registry);
    const army = registry.addArmy(aid, owner, decoded.value);
    return { error: null, payload: { army, turn: registry.turn } };
  }

  function act(aid, pid) {
    if (!registry.initialized) return { error: "ERR STATE", payload: null };
    const army = registry.getArmy(aid);
    const province = registry.getProvince(pid);
    if (!army || !province) return { error: "ERR NOTFOUND", payload: null };
    journal.record("act", registry);
    let result;
    let strength;
    if (army.owner === province.owner) {
      province.garrison += army.strength;
      registry.removeArmy(army.aid);
      result = "reinforced";
      strength = 0;
    } else {
      const attack = attackPower(army, province);
      const defense = defensePower(province);
      if (attack >= defense) {
        province.owner = army.owner;
        province.garrison = 1 + Math.floor((attack - defense) / 5);
        army.strength = Math.max(1, army.strength - Math.floor(defense / 7));
        result = "captured";
      } else {
        province.garrison = Math.max(1, province.garrison - Math.floor(attack / 6));
        army.strength = Math.max(1, army.strength - Math.floor(defense / 6));
        result = "repelled";
      }
      army.location = province.pid;
      strength = army.strength;
    }
    registry.advanceTurn();
    return { error: null, payload: { army, province, result, strength, turn: registry.turn } };
  }

  return { initialize, register, act };
}

module.exports = { createOperations };
