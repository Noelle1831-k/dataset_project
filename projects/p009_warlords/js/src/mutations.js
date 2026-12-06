"use strict";

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

function reject(code) {
  return { ok: false, data: code };
}

function addCommand(world, tokens) {
  if (tokens.length !== 7) {
    return reject("ARGS");
  }
  const provinceId = parser.parsePositive(tokens[1]);
  if (provinceId === null) {
    return reject("ID");
  }
  const name = tokens[2];
  const owner = tokens[3];
  const terrain = tokens[4];
  const troops = parser.parseAmount(tokens[5]);
  const gold = parser.parseAmount(tokens[6]);
  if (!parser.isIdent(name)) {
    return reject("NAME");
  }
  if (!parser.isIdent(owner)) {
    return reject("OWNER");
  }
  if (!parser.isTerrain(terrain)) {
    return reject("TERRAIN");
  }
  if (troops === null || troops > store.terrainCapacity(terrain)) {
    return reject("TROOPS");
  }
  if (gold === null) {
    return reject("GOLD");
  }
  if (store.getProvince(world, provinceId) !== undefined) {
    return reject("DUP_ID");
  }
  if (store.provinceCount(world) >= store.MAX_PROVINCES) {
    return reject("CAPACITY");
  }
  history.record(world);
  store.addRecord(world, provinceId, name, owner, terrain, troops, gold);
  return { ok: true, data: `ADD ${provinceId}` };
}

function findTarget(world, tokens) {
  if (tokens.length !== 3) {
    return { province: null, error: reject("ARGS") };
  }
  const provinceId = parser.parsePositive(tokens[1]);
  if (provinceId === null) {
    return { province: null, error: reject("ID") };
  }
  const province = store.getProvince(world, provinceId);
  if (province === undefined) {
    return { province: null, error: reject("ID_NOT_FOUND") };
  }
  return { province: province, error: null };
}

function buildCommand(world, tokens) {
  const found = findTarget(world, tokens);
  if (found.error !== null) {
    return found.error;
  }
  const province = found.province;
  const requested = parser.parsePositive(tokens[2]);
  if (requested === null) {
    return reject("TROOPS");
  }
  const room = store.terrainCapacity(province.terrain) - province.troops;
  if (room <= 0) {
    return reject("NO_CAPACITY");
  }
  const affordable = Math.floor(province.gold / 3);
  const recruited = Math.min(requested, room, affordable);
  if (recruited <= 0) {
    return reject("NO_GOLD");
  }
  const cost = recruited * 3;
  history.record(world);
  province.troops += recruited;
  province.gold -= cost;
  return {
    ok: true,
    data: `BUILD ${province.id} ${recruited} ${cost} ${province.troops} ${province.gold}`,
  };
}

function combatPower(source, target, sent) {
  const attack = sent * 2 + store.terrainAttack(source.terrain);
  const defense = target.troops + store.terrainDefense(target.terrain);
  return { attack: attack, defense: defense };
}

function raidCommand(world, tokens) {
  if (tokens.length !== 4) {
    return reject("ARGS");
  }
  const sourceId = parser.parsePositive(tokens[1]);
  const targetId = parser.parsePositive(tokens[2]);
  const sent = parser.parsePositive(tokens[3]);
  if (sourceId === null || targetId === null) {
    return reject("ID");
  }
  if (sent === null) {
    return reject("TROOPS");
  }
  if (sourceId === targetId) {
    return reject("SAME_OWNER");
  }
  const source = store.getProvince(world, sourceId);
  const target = store.getProvince(world, targetId);
  if (source === undefined || target === undefined) {
    return reject("ID_NOT_FOUND");
  }
  if (source.owner === target.owner) {
    return reject("SAME_OWNER");
  }
  if (sent > source.troops) {
    return reject("TROOPS");
  }
  const power = combatPower(source, target, sent);
  history.record(world);
  source.troops -= sent;
  let result = "lose";
  let captured = 0;
  let loot = 0;
  if (power.attack > power.defense) {
    const losses = Math.floor(power.defense / 3) + 1;
    let survivors = sent - losses;
    if (survivors < 0) {
      survivors = 0;
    }
    loot = target.gold;
    target.owner = source.owner;
    target.troops = survivors;
    target.gold = 0;
    result = "win";
    captured = 1;
  } else {
    const losses = Math.floor(power.attack / 2);
    target.troops -= losses;
    if (target.troops < 0) {
      target.troops = 0;
    }
  }
  return {
    ok: true,
    data: `RAID ${sourceId} ${targetId} ${result} ${captured} ${loot}`,
  };
}

module.exports = { addCommand, buildCommand, raidCommand };
