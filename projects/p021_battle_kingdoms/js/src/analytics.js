"use strict";

const query = require("./query");
const ranking = require("./ranking");
const { TERRAINS } = require("./store");

function median(values) {
  const ordered = values.slice().sort((a, b) => a - b);
  const count = ordered.length;
  if (count === 0) {
    return 0;
  }
  if (count % 2 === 1) {
    return ordered[Math.floor(count / 2)];
  }
  const left = ordered[count / 2 - 1];
  const right = ordered[count / 2];
  return Math.floor((left + right) / 2);
}

function totals(store) {
  const values = { gold: 0, food: 0, wood: 0, army: 0 };
  let alive = 0;
  for (const kid of store.allIds()) {
    const kingdom = store.get(kid);
    if (!kingdom.alive) {
      continue;
    }
    alive += 1;
    for (const key of Object.keys(values)) {
      values[key] += kingdom[key];
    }
  }
  return { alive, values };
}

function stats(store, undoDepth, undoTotal) {
  const { alive, values } = totals(store);
  const armies = store.aliveIds().map((kid) => store.get(kid).army);
  const meanArmy = alive > 0 ? Math.floor(values.army / alive) : 0;
  const medianArmy = median(armies);
  const strongest = query.richest(store, "army");
  const strongestId = strongest === null ? "-" : strongest[1];
  const top = ranking.leader(store);
  const leaderId = top === null ? "-" : top.id;
  let head = "STATS kingdoms=" + store.allIds().length + " alive=" + alive;
  head += " gold=" + values.gold + " food=" + values.food + " wood=" + values.wood;
  head += " army=" + values.army + " mean_army=" + meanArmy + " median_army=" + medianArmy;
  head += " battles=" + store.battles + " conquests=" + store.conquests;
  head += " strongest=" + strongestId + " tick=" + store.tick;
  head += " undo=" + undoDepth + " recorded=" + undoTotal + " leader=" + leaderId;
  const lines = [head];
  const counts = query.terrainCounts(store);
  for (const name of TERRAINS.slice().sort()) {
    lines.push("TERRAIN " + name + " " + counts[name]);
  }
  return lines.join("\n");
}

module.exports = { median, totals, stats };
