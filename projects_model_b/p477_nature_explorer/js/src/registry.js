"use strict";

const { hasOwn } = require("./lexer");
const { MAX_SPECIES, MAX_OBS } = require("./domain");

function createRegistry() {
  const species = {};
  const observations = {};
  const bySpecies = {};
  const counters = { species: 0, observations: 0, units: 0, points: 0 };

  function speciesCount() {
    return counters.species;
  }

  function getSpecies(sid) {
    return hasOwn(species, sid) ? species[sid] : undefined;
  }

  function addSpecies(entry) {
    if (counters.species >= MAX_SPECIES || getSpecies(entry.sid) !== undefined) {
      return false;
    }
    species[entry.sid] = entry;
    bySpecies[entry.sid] = [];
    counters.species += 1;
    return true;
  }

  function dropSpecies(sid) {
    const entry = getSpecies(sid);
    if (entry === undefined) {
      return null;
    }
    delete species[sid];
    delete bySpecies[sid];
    counters.species -= 1;
    return entry;
  }

  function getObservation(oid) {
    return hasOwn(observations, oid) ? observations[oid] : undefined;
  }

  function addObservation(observation) {
    if (counters.observations >= MAX_OBS || getObservation(observation.oid) !== undefined) {
      return false;
    }
    if (getSpecies(observation.sid) === undefined) {
      return false;
    }
    observations[observation.oid] = observation;
    bySpecies[observation.sid].push(observation.oid);
    counters.observations += 1;
    counters.units += observation.count;
    counters.points += observation.points;
    return true;
  }

  function dropObservation(oid) {
    const observation = getObservation(oid);
    if (observation === undefined) {
      return null;
    }
    delete observations[oid];
    const bucket = hasOwn(bySpecies, observation.sid) ? bySpecies[observation.sid] : [];
    const at = bucket.indexOf(oid);
    if (at >= 0) {
      bucket.splice(at, 1);
    }
    counters.observations -= 1;
    counters.units -= observation.count;
    counters.points -= observation.points;
    return observation;
  }

  function replaceObservation(observation) {
    if (dropObservation(observation.oid) === null) {
      return false;
    }
    return addObservation(observation);
  }

  function observationsFor(sid) {
    const bucket = hasOwn(bySpecies, sid) ? bySpecies[sid] : [];
    return bucket.map((oid) => observations[oid]);
  }

  function allObservations() {
    return Object.keys(observations).map((oid) => observations[oid]);
  }

  function speciesIds() {
    return Object.keys(species);
  }

  function getCounters() {
    return counters;
  }

  return {
    speciesCount: speciesCount,
    getSpecies: getSpecies,
    addSpecies: addSpecies,
    dropSpecies: dropSpecies,
    getObservation: getObservation,
    addObservation: addObservation,
    dropObservation: dropObservation,
    replaceObservation: replaceObservation,
    observationsFor: observationsFor,
    allObservations: allObservations,
    speciesIds: speciesIds,
    getCounters: getCounters,
  };
}

module.exports = { createRegistry };
