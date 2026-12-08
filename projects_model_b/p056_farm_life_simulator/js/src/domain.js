"use strict";

const MAX_PLOTS = 6;
const MAX_PENS = 6;
const FEED_UNIT_COST = 5;

const CROP_TABLE = {
  barley: { cost: 40, need: 2, base: 80, harvest: 6 },
  wheat: { cost: 60, need: 3, base: 120, harvest: 5 },
  corn: { cost: 110, need: 5, base: 220, harvest: 8 },
  pumpkin: { cost: 180, need: 7, base: 400, harvest: 4 },
};

const ANIMAL_TABLE = {
  chicken: { cost: 120, consume: 1, base: 90, yield: 3, product: "egg" },
  goat: { cost: 240, consume: 1, base: 160, yield: 4, product: "goatmilk" },
  cow: { cost: 360, consume: 2, base: 250, yield: 5, product: "milk" },
};

const SEASONS = [
  { name: "spring", bps: 100 },
  { name: "summer", bps: 92 },
  { name: "autumn", bps: 118 },
  { name: "winter", bps: 130 },
];

const WEATHERS = [
  { name: "sunny", bps: 105, step: 2 },
  { name: "cloudy", bps: 100, step: 1 },
  { name: "rain", bps: 88, step: 1 },
  { name: "storm", bps: 75, step: 0 },
];

const CROP_NAMES = Object.keys(CROP_TABLE);
const ANIMAL_NAMES = Object.keys(ANIMAL_TABLE);

function itemBasePrice(item) {
  if (Object.prototype.hasOwnProperty.call(CROP_TABLE, item)) {
    return CROP_TABLE[item].base;
  }
  if (Object.prototype.hasOwnProperty.call(ANIMAL_TABLE, item)) {
    return ANIMAL_TABLE[item].base;
  }
  for (const name of ANIMAL_NAMES) {
    if (ANIMAL_TABLE[name].product === item) {
      return ANIMAL_TABLE[name].base;
    }
  }
  return undefined;
}

function seasonOf(tick) {
  return SEASONS[Math.floor(tick / 12) % 4];
}

function weatherOf(tick) {
  const raw = ((tick * 7) + 5) % 10;
  if (raw <= 3) {
    return WEATHERS[0];
  }
  if (raw <= 6) {
    return WEATHERS[1];
  }
  if (raw <= 8) {
    return WEATHERS[2];
  }
  return WEATHERS[3];
}

function unitPrice(item, tick) {
  const base = itemBasePrice(item);
  if (base === undefined) {
    return undefined;
  }
  let price = Math.floor((base * seasonOf(tick).bps) / 100);
  price = Math.floor((price * weatherOf(tick).bps) / 100);
  return price >= 1 ? price : 1;
}

function newPlot(index) {
  return { id: index, crop: "", progress: 0 };
}

function newPen(index) {
  return { id: index, animal: "", feed: 0, produced: 0, starved: 0 };
}

module.exports = {
  MAX_PLOTS,
  MAX_PENS,
  FEED_UNIT_COST,
  CROP_TABLE,
  ANIMAL_TABLE,
  CROP_NAMES,
  ANIMAL_NAMES,
  itemBasePrice,
  seasonOf,
  weatherOf,
  unitPrice,
  newPlot,
  newPen,
};
