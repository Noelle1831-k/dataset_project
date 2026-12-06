"use strict";

const { isHabitat } = require("./parser");

function medianOf(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const count = ordered.length;
  if (count === 0) {
    return 0;
  }
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function uniqueNameCount(items) {
  const names = [];
  for (const entity of items) {
    let found = false;
    for (const existing of names) {
      if (existing === entity.name) {
        found = true;
        break;
      }
    }
    if (!found) {
      names.push(entity.name);
    }
  }
  return names.length;
}

function cmdStats(store, args) {
  if (args.length !== 1) {
    console.log("ERR ARG");
    return;
  }
  const habitat = args[0];
  if (habitat !== "ALL" && !isHabitat(habitat)) {
    console.log("ERR DOMAIN");
    return;
  }
  const items = [];
  for (const entity of store.items) {
    if (habitat === "ALL" || entity.habitat === habitat) {
      items.push(entity);
    }
  }
  const count = items.length;
  if (count === 0) {
    console.log("STATS 0 0 0 0 0 0 0 0");
    return;
  }
  let totalRarity = 0;
  let totalSightings = 0;
  let minimum = 101;
  let maximum = 0;
  const rarities = [];
  for (const entity of items) {
    totalRarity += entity.rarity;
    totalSightings += entity.count;
    rarities.push(entity.rarity);
    if (entity.rarity < minimum) {
      minimum = entity.rarity;
    }
    if (entity.rarity > maximum) {
      maximum = entity.rarity;
    }
  }
  const mean = Math.floor(totalRarity / count);
  const median = medianOf(rarities);
  const unique = uniqueNameCount(items);
  console.log("STATS " + count + " " + totalRarity + " " + mean + " " +
    median + " " + minimum + " " + maximum + " " + unique + " " +
    totalSightings);
}

module.exports = { medianOf, uniqueNameCount, cmdStats };
