"use strict";

// State transitions: INIT, ADD, UPDATE and DELETE with invariant checks.

const parser = require("./parser");
const store = require("./store");
const analytics = require("./analytics");
const history = require("./history");

function cmdInit(world, toks) {
  if (toks.length !== 3) {
    return ["ERR ARGS"];
  }
  const capacity = parser.parseUint(toks[1]);
  const budget = parser.parseUint(toks[2]);
  if (!parser.inRange(capacity, 1, 1000)) {
    return ["ERR RANGE"];
  }
  if (!parser.inRange(budget, 0, 100000000)) {
    return ["ERR RANGE"];
  }
  world.reset(capacity, budget);
  return [`OK INIT ${capacity} ${budget}`];
}

function cmdAdd(world, toks) {
  if (toks.length !== 9) {
    return ["ERR ARGS"];
  }
  const cid = toks[1];
  if (!parser.validId(cid)) {
    return ["ERR DOMAIN"];
  }
  const name = toks[2];
  if (!parser.validName(name)) {
    return ["ERR DOMAIN"];
  }
  const parts = [];
  for (let idx = 0; idx < 4; idx += 1) {
    const parsed = parser.parsePartChecked(toks[3 + idx]);
    if (parsed.code !== null) {
      return ["ERR " + parsed.code];
    }
    parts.push([parsed.name, parsed.quality]);
  }
  const ci = parser.colorIndex(toks[7]);
  if (ci < 0) {
    return ["ERR DOMAIN"];
  }
  const pi = parser.patternIndex(toks[8]);
  if (pi < 0) {
    return ["ERR DOMAIN"];
  }
  if (world.find(cid) !== undefined) {
    return ["ERR DUP"];
  }
  if (world.isFull()) {
    return ["ERR FULL"];
  }
  const creature = new store.Creature(cid, name, parts, ci, pi);
  analytics.derive(creature);
  if (world.totalCost + creature.cost > world.budget) {
    return ["ERR BUDGET"];
  }
  world.insert(creature);
  history.push(world, { kind: "add", cid: cid });
  return [`OK ADD ${cid} ${creature.cost}`];
}

function cmdUpdate(world, toks) {
  if (toks.length !== 4) {
    return ["ERR ARGS"];
  }
  const slot = parser.slotIndex(toks[2]);
  if (slot < 0) {
    return ["ERR DOMAIN"];
  }
  const quality = parser.parseUint(toks[3]);
  if (quality === null) {
    return ["ERR INT"];
  }
  if (!parser.inRange(quality, 1, 100)) {
    return ["ERR RANGE"];
  }
  const creature = world.find(toks[1]);
  if (creature === undefined) {
    return ["ERR NOENT"];
  }
  const oldCost = creature.cost;
  const oldQuality = creature.parts[slot][1];
  analytics.rewriteQuality(creature, slot, quality);
  const delta = creature.cost - oldCost;
  if (world.totalCost + delta > world.budget) {
    analytics.rewriteQuality(creature, slot, oldQuality);
    return ["ERR BUDGET"];
  }
  world.totalCost += delta;
  history.push(world, {
    kind: "update", cid: creature.cid, slot: slot,
    oldQuality: oldQuality, oldCost: oldCost,
  });
  return [`OK UPDATE ${creature.cid} ${oldCost} ${creature.cost}`];
}

function cmdDelete(world, toks) {
  if (toks.length !== 2) {
    return ["ERR ARGS"];
  }
  const cid = toks[1];
  if (!parser.validId(cid)) {
    return ["ERR DOMAIN"];
  }
  const creature = world.find(cid);
  if (creature === undefined) {
    return ["ERR NOENT"];
  }
  world.remove(cid);
  history.push(world, { kind: "delete", creature: creature });
  return [`OK DELETE ${cid} ${creature.cost}`];
}

module.exports = { cmdInit, cmdAdd, cmdUpdate, cmdDelete };
