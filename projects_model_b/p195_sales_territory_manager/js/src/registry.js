"use strict";

// Indexed repository owning both entity maps and capacity policy.
const MAX_REPS = 4096;
const MAX_TERRITORIES = 4096;

function createRegistry() {
  const representatives = new Map();
  const territories = new Map();

  function addRepresentative(rep) {
    if (representatives.has(rep.repId) || representatives.size >= MAX_REPS) {
      return false;
    }
    representatives.set(rep.repId, rep);
    return true;
  }

  function getRepresentative(repId) {
    return representatives.get(repId);
  }

  function putTerritory(territory) {
    if (!territories.has(territory.territoryId) && territories.size >= MAX_TERRITORIES) {
      return false;
    }
    territories.set(territory.territoryId, territory);
    return true;
  }

  function getTerritory(territoryId) {
    return territories.get(territoryId);
  }

  function discardTerritory(territoryId) {
    territories.delete(territoryId);
  }

  function allTerritories() {
    const keys = Array.from(territories.keys()).sort();
    return keys.map((key) => territories.get(key));
  }

  function counts() {
    return { representatives: representatives.size, territories: territories.size };
  }

  return {
    addRepresentative,
    getRepresentative,
    putTerritory,
    getTerritory,
    discardTerritory,
    allTerritories,
    counts,
  };
}

module.exports = { createRegistry, MAX_REPS, MAX_TERRITORIES };
