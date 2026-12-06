"use strict";

const { TERRAINS } = require("./store");

function detailLine(kingdom) {
  const flag = kingdom.alive ? "YES" : "NO";
  const parts = [
    "STATE", kingdom.id, kingdom.name, flag,
    String(kingdom.gold), String(kingdom.food), String(kingdom.wood),
    String(kingdom.army), String(kingdom.farms), String(kingdom.mines),
    String(kingdom.mills), String(kingdom.barracks), String(kingdom.score()),
  ];
  return parts.join(" ");
}

function state(store, kid) {
  if (kid !== undefined && kid !== null) {
    const kingdom = store.get(kid);
    if (kingdom === undefined) {
      return "ERR NOTFOUND";
    }
    return detailLine(kingdom);
  }
  const ids = store.allIds();
  return "LIST " + ids.length + (ids.length > 0 ? " " + ids.join(" ") : "");
}

function terrainCounts(store) {
  const counts = {};
  for (const name of TERRAINS) {
    counts[name] = 0;
  }
  for (const kid of store.allIds()) {
    const kingdom = store.get(kid);
    if (kingdom.alive) {
      counts[kingdom.terrain] += 1;
    }
  }
  return counts;
}

function richest(store, key) {
  let best = null;
  for (const kid of store.allIds()) {
    const kingdom = store.get(kid);
    if (!kingdom.alive) {
      continue;
    }
    const value = kingdom[key];
    if (best === null || value > best[0]) {
      best = [value, kid];
    }
  }
  return best;
}

module.exports = { detailLine, state, terrainCounts, richest };
