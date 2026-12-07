"use strict";

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

function handleAdd(world, tokens) {
  const args = parser.parseArgs(tokens, 5);
  if (args === null) {
    return parser.err("ARGS");
  }
  const [monsterId, zone, threat, hp, reward] = args;
  if (!parser.inRange(monsterId, 1, store.MAX_ID)) {
    return parser.err("RANGE");
  }
  if (!parser.inRange(zone, 1, 9) || !parser.inRange(threat, 1, 5)) {
    return parser.err("RANGE");
  }
  if (!parser.inRange(hp, 1, 100000) || !parser.inRange(reward, 0, store.MAX_ID)) {
    return parser.err("RANGE");
  }
  if (store.findMonster(world, monsterId) !== null) {
    return parser.err("DUP");
  }
  if (world.roster.length >= world.capacity) {
    return parser.err("FULL");
  }

  history.record(world);
  world.roster.push({
    id: monsterId,
    zone: zone,
    threat: threat,
    hp: hp,
    reward: reward,
    status: store.STATUS_ACTIVE,
    tracked: 0,
  });
  return ["OK ADD " + monsterId];
}

function handleTrack(world, tokens) {
  const args = parser.parseArgs(tokens, 1);
  if (args === null) {
    return parser.err("ARGS");
  }
  const mon = store.findMonster(world, args[0]);
  if (mon === null) {
    return parser.err("NOT_FOUND");
  }
  if (mon.status !== store.STATUS_ACTIVE) {
    return parser.err("STATE");
  }

  history.record(world);
  mon.tracked += 1;
  world.tracks += 1;
  return ["OK TRACK " + args[0] + " " + mon.tracked];
}

function handleStrike(world, tokens) {
  const args = parser.parseArgs(tokens, 2);
  if (args === null) {
    return parser.err("ARGS");
  }
  const monsterId = args[0];
  const damage = args[1];
  if (!parser.inRange(damage, 1, 100000)) {
    return parser.err("RANGE");
  }
  const mon = store.findMonster(world, monsterId);
  if (mon === null) {
    return parser.err("NOT_FOUND");
  }
  if (mon.status !== store.STATUS_ACTIVE) {
    return parser.err("STATE");
  }

  history.record(world);
  const applied = damage > mon.hp ? mon.hp : damage;
  mon.hp -= applied;
  world.totalDamage += applied;

  if (mon.hp <= 0) {
    mon.hp = 0;
    mon.status = store.STATUS_HUNTED;
    world.hunted += 1;
    const bounty = mon.reward + mon.threat * 100;
    world.totalReward += bounty;
    return ["HIT " + monsterId + " 0 " + bounty];
  }
  return ["HIT " + monsterId + " " + mon.hp + " 0"];
}

function handleEscape(world, tokens) {
  const args = parser.parseArgs(tokens, 1);
  if (args === null) {
    return parser.err("ARGS");
  }
  const mon = store.findMonster(world, args[0]);
  if (mon === null) {
    return parser.err("NOT_FOUND");
  }
  if (mon.status !== store.STATUS_ACTIVE) {
    return parser.err("STATE");
  }

  history.record(world);
  store.removeMonster(world, args[0]);
  world.escaped += 1;
  return ["OK ESCAPE " + args[0]];
}

module.exports = { handleAdd, handleTrack, handleStrike, handleEscape };
