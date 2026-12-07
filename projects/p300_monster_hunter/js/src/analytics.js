"use strict";

const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function integerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function huntedBounties(world) {
  const values = [];
  for (const mon of query.huntedRoster(world)) {
    values.push(ranking.bountyOf(mon));
  }
  return values;
}

function meanActiveHp(world) {
  const count = store.activeCount(world);
  if (count === 0) {
    return 0;
  }
  return Math.floor(store.activeHpTotal(world) / count);
}

function statsLine(world) {
  return (
    "STATS active=" + store.activeCount(world) +
    " hunted=" + world.hunted +
    " escaped=" + world.escaped +
    " reward=" + world.totalReward +
    " damage=" + world.totalDamage +
    " tracks=" + world.tracks +
    " undos=" + world.undos +
    " avg_hp=" + meanActiveHp(world) +
    " median_bounty=" + integerMedian(huntedBounties(world)) +
    " max_threat=" + store.maxActiveThreat(world)
  );
}

function handleStats(world, tokens) {
  if (tokens.length !== 1) {
    return parser.err("ARGS");
  }
  return [statsLine(world)];
}

module.exports = { integerMedian, huntedBounties, meanActiveHp, statsLine, handleStats };
