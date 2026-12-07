"use strict";

// Range filtering over part qualities and deterministic listing.

const parser = require("./parser");

function cmdList(world, toks) {
  if (toks.length !== 4) {
    return ["ERR ARGS"];
  }
  const slot = parser.slotIndex(toks[1]);
  if (slot < 0) {
    return ["ERR DOMAIN"];
  }
  const lo = parser.parseUint(toks[2]);
  if (lo === null) {
    return ["ERR INT"];
  }
  const hi = parser.parseUint(toks[3]);
  if (hi === null) {
    return ["ERR INT"];
  }
  if (!parser.inRange(lo, 1, 100) || !parser.inRange(hi, 1, 100)) {
    return ["ERR RANGE"];
  }
  if (lo > hi) {
    return ["ERR RANGE"];
  }
  const matches = [];
  for (const creature of world.allCreatures()) {
    const quality = creature.parts[slot][1];
    if (quality < lo) {
      continue;
    }
    if (quality > hi) {
      continue;
    }
    matches.push({ creature: creature, quality: quality });
  }
  const lines = ["LIST " + matches.length];
  for (const match of matches) {
    lines.push(`${match.creature.cid} ${match.quality} ${match.creature.name}`);
  }
  return lines;
}

module.exports = { cmdList };
