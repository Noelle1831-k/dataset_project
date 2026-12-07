"use strict";

// Deterministic multi-key ranking with identifier tie-breaking.

const parser = require("./parser");

function metricValue(creature, metric) {
  if (metric === 0) {
    return creature.power;
  } else if (metric === 1) {
    return creature.agility;
  } else if (metric === 2) {
    return creature.charm;
  } else if (metric === 3) {
    return creature.cost;
  } else {
    return creature.total;
  }
}

function cmdTop(world, toks) {
  if (toks.length !== 3) {
    return ["ERR ARGS"];
  }
  const k = parser.parseUint(toks[1]);
  if (k === null) {
    return ["ERR INT"];
  }
  if (!parser.inRange(k, 1, 1000)) {
    return ["ERR RANGE"];
  }
  const metric = parser.metricIndex(toks[2]);
  if (metric < 0) {
    return ["ERR DOMAIN"];
  }
  const rows = [];
  for (const creature of world.allCreatures()) {
    rows.push({ creature: creature, value: metricValue(creature, metric) });
  }
  rows.sort((left, right) => {
    if (left.value !== right.value) {
      return right.value - left.value;
    }
    if (left.creature.cid < right.creature.cid) {
      return -1;
    }
    if (left.creature.cid > right.creature.cid) {
      return 1;
    }
    return 0;
  });
  const shown = rows.slice(0, k);
  const lines = ["TOP " + shown.length];
  for (const row of shown) {
    lines.push(`${row.creature.cid} ${row.value} ${row.creature.name}`);
  }
  return lines;
}

module.exports = { metricValue, cmdTop };
