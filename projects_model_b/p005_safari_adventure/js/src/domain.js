"use strict";

const SPECIES_BASE = Object.freeze({
  LION: 12,
  ELEPHANT: 10,
  RHINO: 15,
  CHEETAH: 9,
  GIRAFFE: 7,
  ZEBRA: 5,
  HIPPO: 6,
});
const ZONES = Object.freeze(["NORTH", "SOUTH", "EAST", "WEST"]);
const MAX_ID = 9999;
const MAX_COUNT = 50;
const MAX_DISTANCE = 99;

class DomainRuleError extends Error {
  constructor(code = "BAD_VALUE") {
    super(code);
    this.code = code;
  }
}

function speciesBase(species) {
  if (!Object.prototype.hasOwnProperty.call(SPECIES_BASE, species)) {
    throw new DomainRuleError("BAD_VALUE");
  }
  return SPECIES_BASE[species];
}

function zoneCode(zone) {
  if (!ZONES.includes(zone)) throw new DomainRuleError("BAD_VALUE");
  return zone;
}

function sightingValue(species, count, distance) {
  const bonus = 30 - distance > 0 ? 30 - distance : 0;
  return speciesBase(species) * count + 2 * bonus;
}

function validateIdentity(ident, count, distance) {
  if (ident < 1 || ident > MAX_ID) throw new DomainRuleError();
  if (count < 1 || count > MAX_COUNT) throw new DomainRuleError();
  if (distance < 0 || distance > MAX_DISTANCE) throw new DomainRuleError();
}

function maxShots(sighting) {
  return sighting.count * 2;
}

function createSighting(ident, species, zone, count, distance) {
  speciesBase(species);
  zoneCode(zone);
  validateIdentity(ident, count, distance);
  return {
    id: ident,
    species,
    zone,
    count,
    distance,
    photos: 0,
    conservation: 0,
  };
}

function sightingToState(sighting) {
  return {
    id: sighting.id,
    species: sighting.species,
    zone: sighting.zone,
    count: sighting.count,
    distance: sighting.distance,
    photos: sighting.photos,
    conservation: sighting.conservation,
  };
}

function sightingFromState(state) {
  return {
    id: Number(state.id),
    species: String(state.species),
    zone: String(state.zone),
    count: Number(state.count),
    distance: Number(state.distance),
    photos: Number(state.photos),
    conservation: Number(state.conservation),
  };
}

module.exports = {
  SPECIES_BASE,
  ZONES,
  DomainRuleError,
  speciesBase,
  zoneCode,
  sightingValue,
  validateIdentity,
  maxShots,
  createSighting,
  sightingToState,
  sightingFromState,
};
