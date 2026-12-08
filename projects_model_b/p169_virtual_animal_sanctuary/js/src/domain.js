"use strict";

const ACTIVE = "active";
const RELEASED = "released";

const SPECIES = new Set(["owl", "fox", "otter", "turtle", "bear"]);
const HABITATS = new Set(["aviary", "wetland", "forest", "burrow"]);
const CARE_KINDS = new Set(["feed", "heal", "enrich"]);
const STATUSES = new Set([ACTIVE, RELEASED]);

const CAPACITY = { aviary: 4, wetland: 6, forest: 5, burrow: 3 };
const CARING = { feed: [4, 1], heal: [2, 6], enrich: [7, 0] };

const WELLBEING_CAP = 100;
const RELEASE_FLOOR = 80;
const CONSERVATION_SCALE = 10000;
const OUTLIER_BAND = 20;

function createAnimal(ident, species, habitat, health, wellness, status, careUnits) {
  return { ident, species, habitat, health, wellness, status, careUnits };
}

function cloneAnimal(animal) {
  return createAnimal(animal.ident, animal.species, animal.habitat,
    animal.health, animal.wellness, animal.status, animal.careUnits);
}

function buildAnimal(ident, species, habitat, health) {
  const wellness = Math.floor((health * 3) / 5);
  return createAnimal(ident, species, habitat, health, wellness, ACTIVE, 0);
}

function scoreOf(animal) {
  return animal.wellness * 10 + animal.health;
}

function applyCare(animal, kind, units) {
  const gains = CARING[kind];
  animal.wellness = Math.min(WELLBEING_CAP, animal.wellness + gains[0] * units);
  animal.health = Math.min(WELLBEING_CAP, animal.health + gains[1] * units);
  animal.careUnits += units;
}

function canRelease(animal) {
  return animal.status === ACTIVE && animal.wellness >= RELEASE_FLOOR;
}

function isOutlier(wellness, mean) {
  return Math.abs(wellness - mean) >= OUTLIER_BAND;
}

module.exports = {
  ACTIVE,
  RELEASED,
  SPECIES,
  HABITATS,
  CARE_KINDS,
  STATUSES,
  CAPACITY,
  WELLBEING_CAP,
  RELEASE_FLOOR,
  CONSERVATION_SCALE,
  createAnimal,
  cloneAnimal,
  buildAnimal,
  scoreOf,
  applyCare,
  canRelease,
  isOutlier,
};
