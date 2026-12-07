"use strict";

const history = require("./history");
const store = require("./store");

function initCommand(oxygen, capacity) {
  const state = store.createState(oxygen, capacity);
  console.log(`OK INIT oxygen=${oxygen} capacity=${capacity}`);
  return state;
}

function diveCommand(state, siteId) {
  const siteIndex = store.findSite(siteId);
  if (siteIndex === null) {
    console.log("ERR SITE");
    return;
  }
  const site = store.SITES[siteIndex];
  const cost = Math.floor(site.depth / 10) + site.hazard;
  if (state.oxygen < cost) {
    console.log("ERR OXYGEN");
    return;
  }
  history.pushHistory(state);
  state.oxygen -= cost;
  state.current = siteIndex;
  state.visits[siteIndex] += 1;
  state.dives += 1;
  state.ops += 1;
  console.log(`OK DIVE ${site.id} oxygen=${state.oxygen}`);
}

function scanCommand(state) {
  if (state.current === null) {
    console.log("ERR NO_SITE");
    return;
  }
  const siteId = store.SITES[state.current].id;
  let target = null;
  for (let index = 0; index < store.TREASURES.length; index += 1) {
    const item = store.TREASURES[index];
    if (item.site === siteId) {
      if (!state.revealed[index] && !state.collected[index]) {
        target = index;
        break;
      }
    }
  }
  if (target === null) {
    console.log("ERR EXHAUSTED");
    return;
  }
  const cost = 2 + store.SITES[state.current].hazard;
  if (state.oxygen < cost) {
    console.log("ERR OXYGEN");
    return;
  }
  history.pushHistory(state);
  state.oxygen -= cost;
  state.revealed[target] = true;
  state.scans += 1;
  state.ops += 1;
  console.log(`OK SCAN ${store.TREASURES[target].id} oxygen=${state.oxygen}`);
}

function collectCommand(state, treasureId) {
  if (state.current === null) {
    console.log("ERR NO_SITE");
    return;
  }
  const index = store.findTreasure(treasureId);
  if (index === null) {
    console.log("ERR ID");
    return;
  }
  const item = store.TREASURES[index];
  const siteId = store.SITES[state.current].id;
  if (item.site !== siteId) {
    console.log("ERR SITE");
    return;
  }
  if (state.collected[index]) {
    console.log("ERR COLLECTED");
    return;
  }
  if (!state.revealed[index]) {
    console.log("ERR HIDDEN");
    return;
  }
  const cost = Math.floor((item.weight + 1) / 2);
  if (state.oxygen < cost) {
    console.log("ERR OXYGEN");
    return;
  }
  const used = store.usedWeight(state);
  if (used + item.weight > state.capacity) {
    console.log("ERR CAPACITY");
    return;
  }
  history.pushHistory(state);
  state.oxygen -= cost;
  state.collected[index] = true;
  state.score += item.value;
  state.ops += 1;
  const afterUsed = store.usedWeight(state);
  console.log(`OK COLLECT ${item.id} value=${item.value} oxygen=${state.oxygen} used=${afterUsed}`);
}

module.exports = { initCommand, diveCommand, scanCommand, collectCommand };
