"use strict";

const store = require("./store");

function revealedCount(state, siteIndex) {
  const siteId = store.SITES[siteIndex].id;
  let total = 0;
  for (let index = 0; index < store.TREASURES.length; index += 1) {
    if (store.TREASURES[index].site === siteId && state.revealed[index]) {
      total += 1;
    }
  }
  return total;
}

function printSite(state, index) {
  const site = store.SITES[index];
  console.log(`SITE ${site.id} depth=${site.depth} hazard=${site.hazard} state=${store.siteState(state, index)} revealed=${revealedCount(state, index)} available=${store.availableCount(state, index)} visits=${state.visits[index]}`);
}

function statusView(state) {
  const used = store.usedWeight(state);
  const siteId = state.current === null ? "NONE" : store.SITES[state.current].id;
  console.log(`STATUS site=${siteId} oxygen=${state.oxygen} capacity=${state.capacity} used=${used} score=${state.score} actions=${state.ops} undos=${state.undos} dives=${state.dives} scans=${state.scans}`);
}

function inventoryView(state) {
  let count = 0;
  let valueSum = 0;
  let weightSum = 0;
  for (let index = 0; index < store.TREASURES.length; index += 1) {
    if (state.collected[index]) {
      count += 1;
      valueSum += store.TREASURES[index].value;
      weightSum += store.TREASURES[index].weight;
    }
  }
  console.log(`INVENTORY count=${count} value=${valueSum} weight=${weightSum}`);
  for (let index = 0; index < store.TREASURES.length; index += 1) {
    if (state.collected[index]) {
      const item = store.TREASURES[index];
      console.log(`ITEM ${item.id} value=${item.value} weight=${item.weight}`);
    }
  }
}

function queryCommand(state, args) {
  if (args.length === 0) {
    console.log("ERR ARG");
    return;
  }
  const kind = args[0];
  if (kind === "STATUS" && args.length === 1) {
    statusView(state);
    return;
  }
  if (kind === "SITES" && args.length === 1) {
    console.log(`SITES count=${store.SITES.length}`);
    for (let index = 0; index < store.SITES.length; index += 1) {
      printSite(state, index);
    }
    return;
  }
  if (kind === "SITE" && args.length === 2) {
    const index = store.findSite(args[1]);
    if (index === null) {
      console.log("ERR SITE");
      return;
    }
    printSite(state, index);
    return;
  }
  if (kind === "TREASURE" && args.length === 2) {
    const index = store.findTreasure(args[1]);
    if (index === null) {
      console.log("ERR ID");
      return;
    }
    const item = store.TREASURES[index];
    console.log(`TREASURE ${item.id} site=${item.site} value=${item.value} weight=${item.weight} status=${store.treasureState(state, index)}`);
    return;
  }
  if (kind === "INVENTORY" && args.length === 1) {
    inventoryView(state);
    return;
  }
  console.log("ERR ARG");
}

module.exports = { queryCommand };
