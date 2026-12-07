"use strict";

const { aliveEntities, threatOf } = require("./store");

const MAX_RANK = 48;

function compareThreat(left, right) {
  const a = threatOf(left);
  const b = threatOf(right);
  if (a !== b) {
    return b - a;
  }
  if (left.ident < right.ident) {
    return -1;
  }
  if (left.ident > right.ident) {
    return 1;
  }
  return 0;
}

function orderEntities(world) {
  const chosen = aliveEntities(world);
  chosen.sort(compareThreat);
  return chosen;
}

function rank(world, k) {
  const chosen = orderEntities(world);
  let count = k;
  if (count > chosen.length) {
    count = chosen.length;
  }
  const lines = ["RANK " + count];
  for (let i = 0; i < count; i += 1) {
    const entity = chosen[i];
    lines.push("R " + (i + 1) + " " + entity.ident + " " + threatOf(entity));
  }
  return lines;
}

function topEntity(world) {
  const chosen = orderEntities(world);
  if (chosen.length === 0) {
    return null;
  }
  return chosen[0];
}

module.exports = { MAX_RANK, compareThreat, orderEntities, rank, topEntity };
