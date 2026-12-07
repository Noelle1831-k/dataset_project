"use strict";

// Derived metric algebra, tiers and aggregate statistics.

const parser = require("./parser");

const COLOR_POWER = [5, 0, 0, 0, 9, 0];
const COLOR_AGILITY = [0, 5, 0, 0, 0, 7];
const COLOR_CHARM = [0, 0, 5, 7, 0, 0];
const PATTERN_MULT = [100, 110, 120, 130];
const PATTERN_CHARM = [0, 3, 5, 8];

function tierOf(total) {
  if (total >= 400) {
    return "legendary";
  } else if (total >= 280) {
    return "epic";
  } else if (total >= 180) {
    return "rare";
  } else {
    return "common";
  }
}

function derive(creature) {
  const head = creature.parts[0][1];
  const body = creature.parts[1][1];
  const wings = creature.parts[2][1];
  const tail = creature.parts[3][1];
  const ci = creature.color;
  const pi = creature.pattern;
  const base = 2 * head + 3 * body + 2 * wings + tail;
  creature.cost = Math.floor((base * PATTERN_MULT[pi]) / 100);
  creature.power = 2 * head + body + wings + COLOR_POWER[ci];
  creature.agility = head + 2 * wings + tail + COLOR_AGILITY[ci];
  creature.charm = body + 2 * tail + wings + COLOR_CHARM[ci] + PATTERN_CHARM[pi];
  creature.total = creature.power + creature.agility + creature.charm;
}

function rewriteQuality(creature, slot, quality) {
  creature.parts[slot][1] = quality;
  derive(creature);
}

function medianCost(creatures) {
  if (creatures.length === 0) {
    return 0;
  }
  const costs = creatures.map((c) => c.cost).sort((a, b) => a - b);
  return costs[Math.floor((costs.length - 1) / 2)];
}

function cmdStats(world) {
  const creatures = world.allCreatures();
  const n = creatures.length;
  let meanCost = 0;
  let meanPower = 0;
  let median = 0;
  let minPower = 0;
  let maxPower = 0;
  if (n > 0) {
    meanCost = Math.floor(world.totalCost / n);
    meanPower = Math.floor(world.sumOf("power") / n);
    median = medianCost(creatures);
    minPower = creatures[0].power;
    maxPower = creatures[0].power;
    for (const c of creatures) {
      if (c.power < minPower) {
        minPower = c.power;
      }
      if (c.power > maxPower) {
        maxPower = c.power;
      }
    }
  }
  const tiers = { common: 0, rare: 0, epic: 0, legendary: 0 };
  const colorCounts = [0, 0, 0, 0, 0, 0];
  const patternCounts = [0, 0, 0, 0];
  for (const c of creatures) {
    tiers[tierOf(c.total)] += 1;
    colorCounts[c.color] += 1;
    patternCounts[c.pattern] += 1;
  }
  const colorLabels = parser.COLORS.map((label, i) => label + "=" + colorCounts[i]);
  const patternLabels = parser.PATTERNS.map((label, i) => label + "=" + patternCounts[i]);
  return [
    `STATS count=${n} cost=${world.totalCost} free=${world.freeBudget()}`,
    `MEAN cost=${meanCost} power=${meanPower}`,
    `MEDIAN cost=${median}`,
    `RANGE power ${minPower} ${maxPower}`,
    `TIERS common=${tiers.common} rare=${tiers.rare} epic=${tiers.epic} legendary=${tiers.legendary}`,
    "COLORS " + colorLabels.join(" "),
    "PATTERNS " + patternLabels.join(" "),
  ];
}

module.exports = { tierOf, derive, rewriteQuality, medianCost, cmdStats };
