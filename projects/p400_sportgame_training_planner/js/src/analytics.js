"use strict";

function totalVolume(store) {
  let total = 0;
  for (let index = 0; index < store.items.length; index += 1) {
    total += store.items[index].volume();
  }
  return total;
}

function totalTonnage(store) {
  let total = 0;
  let index = 0;
  while (index < store.items.length) {
    total += store.items[index].tonnage();
    index += 1;
  }
  return total;
}

function maxTonnage(store) {
  let best = 0;
  for (let index = 0; index < store.items.length; index += 1) {
    if (store.items[index].tonnage() > best) {
      best = store.items[index].tonnage();
    }
  }
  return best;
}

function medianTonnage(store) {
  const values = [];
  for (let index = 0; index < store.items.length; index += 1) {
    values.push(store.items[index].tonnage());
  }
  values.sort((a, b) => a - b);
  const count = values.length;
  if (count === 0) {
    return 0;
  }
  if (count % 2 === 1) {
    return values[Math.floor(count / 2)];
  }
  const low = values[count / 2 - 1];
  const high = values[count / 2];
  return Math.floor((low + high) / 2);
}

function renderStats(store) {
  const count = store.items.length;
  const volume = totalVolume(store);
  const tonnage = totalTonnage(store);
  const cost = store.usedCost();
  let meanVolume = 0;
  if (count > 0) {
    meanVolume = Math.floor(volume / count);
  }
  return "STATS " + count + " " + volume + " " + tonnage + " " + cost + " " +
    meanVolume + " " + medianTonnage(store) + " " + maxTonnage(store);
}

function renderState(store) {
  return "STATE " + store.athlete + " " + store.sport + " " + store.capacity + " " +
    store.usedCost() + " " + store.items.length;
}

module.exports = { totalVolume, totalTonnage, maxTonnage, medianTonnage, renderStats, renderState };
