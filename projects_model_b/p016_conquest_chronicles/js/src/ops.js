"use strict";

const { DomainError, buildProvince, ensureTroops, terrainMultiplier,
  LIMITS } = require("./domain");
const { boundedInt } = require("./lexer");

function createOperationEngine(registry, journal) {
  function register(args) {
    const pid = boundedInt(args[0], LIMITS.idMin, LIMITS.idMax);
    const garrison = boundedInt(args[2], 0, LIMITS.garrisonMax);
    const resource = boundedInt(args[3], 0, LIMITS.resourceMax);
    const tech = boundedInt(args[4], 0, LIMITS.techMax);
    const owner = boundedInt(args[5], 0, LIMITS.ownerMax);
    const province = buildProvince(pid, args[1], garrison,
      resource, tech, owner);
    if (registry.has(pid)) {
      throw new DomainError("EXISTS");
    }
    journal.record(registry);
    registry.add(province);
    return `OK REGISTER ${pid}`;
  }

  function muster(args) {
    const pid = boundedInt(args[0], LIMITS.idMin, LIMITS.idMax);
    const troops = boundedInt(args[1], LIMITS.troopMin, LIMITS.troopMax);
    const province = registry.getOrFail(pid);
    if (province.owner !== 1) {
      throw new DomainError("STATE");
    }
    ensureTroops(troops);
    const cost = troops * 3;
    if (province.resource < cost) {
      throw new DomainError("RESOURCE");
    }
    if (province.garrison + troops > LIMITS.garrisonMax) {
      throw new DomainError("RANGE");
    }
    journal.record(registry);
    province.resource -= cost;
    province.garrison += troops;
    return `OK MUSTER ${pid} ${province.garrison}`;
  }

  function march(args) {
    const sourceId = boundedInt(args[0], LIMITS.idMin, LIMITS.idMax);
    const targetId = boundedInt(args[1], LIMITS.idMin, LIMITS.idMax);
    const troops = boundedInt(args[2], LIMITS.troopMin, LIMITS.troopMax);
    if (sourceId === targetId) {
      throw new DomainError("STATE");
    }
    const source = registry.getOrFail(sourceId);
    const target = registry.getOrFail(targetId);
    if (source.owner !== 1 || target.owner === 1) {
      throw new DomainError("STATE");
    }
    ensureTroops(troops);
    if (source.garrison < troops) {
      throw new DomainError("FORCE");
    }
    const attack = Math.floor(troops * (10000 + source.tech) / 10000);
    const multiplier = terrainMultiplier(target.terrain);
    const defence = Math.floor(target.garrison * multiplier / 1000);
    journal.record(registry);
    source.garrison -= troops;
    if (attack > defence) {
      target.owner = 1;
      target.garrison = Math.max(1, Math.floor((attack - defence) / 2));
      target.tech = Math.max(target.tech, Math.floor(source.tech / 2));
      return `OK CONQUER ${targetId} ${target.garrison}`;
    }
    const removed = Math.floor(
      Math.floor(attack * 1000 / multiplier) / 2);
    target.garrison = Math.max(0, target.garrison - removed);
    return `OK REPEL ${targetId} ${target.garrison}`;
  }

  return { register, muster, march };
}

module.exports = { createOperationEngine };
