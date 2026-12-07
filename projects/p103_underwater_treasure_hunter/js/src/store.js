"use strict";

const SITES = [
  { id: "S1", depth: 20, hazard: 1 },
  { id: "S2", depth: 45, hazard: 2 },
  { id: "S3", depth: 70, hazard: 3 },
  { id: "S4", depth: 90, hazard: 4 },
  { id: "S5", depth: 30, hazard: 0 },
];

const TREASURES = [
  { id: "T01", site: "S1", value: 120, weight: 4 },
  { id: "T02", site: "S1", value: 80, weight: 2 },
  { id: "T03", site: "S2", value: 300, weight: 7 },
  { id: "T04", site: "S2", value: 150, weight: 3 },
  { id: "T05", site: "S3", value: 500, weight: 10 },
  { id: "T06", site: "S3", value: 210, weight: 5 },
  { id: "T07", site: "S4", value: 800, weight: 15 },
  { id: "T08", site: "S4", value: 400, weight: 8 },
  { id: "T09", site: "S5", value: 60, weight: 1 },
  { id: "T10", site: "S5", value: 300, weight: 6 },
  { id: "T11", site: "S4", value: 300, weight: 7 },
];

function createState(oxygen, capacity) {
  return {
    initialized: true,
    oxygen,
    capacity,
    current: null,
    score: 0,
    ops: 0,
    undos: 0,
    dives: 0,
    scans: 0,
    visits: new Array(SITES.length).fill(0),
    revealed: new Array(TREASURES.length).fill(false),
    collected: new Array(TREASURES.length).fill(false),
    history: [],
  };
}

function findSite(siteId) {
  for (let index = 0; index < SITES.length; index += 1) {
    if (SITES[index].id === siteId) {
      return index;
    }
  }
  return null;
}

function findTreasure(treasureId) {
  for (let index = 0; index < TREASURES.length; index += 1) {
    if (TREASURES[index].id === treasureId) {
      return index;
    }
  }
  return null;
}

function usedWeight(state) {
  let total = 0;
  for (let index = 0; index < TREASURES.length; index += 1) {
    if (state.collected[index]) {
      total += TREASURES[index].weight;
    }
  }
  return total;
}

function visitedCount(state) {
  let total = 0;
  for (const count of state.visits) {
    if (count > 0) {
      total += 1;
    }
  }
  return total;
}

function siteState(state, index) {
  if (state.current === index) {
    return "CURRENT";
  }
  if (state.visits[index] > 0) {
    return "VISITED";
  }
  return "UNSEEN";
}

function treasureState(state, index) {
  if (state.collected[index]) {
    return "COLLECTED";
  }
  if (state.revealed[index]) {
    return "REVEALED";
  }
  return "HIDDEN";
}

function availableCount(state, siteIndex) {
  let total = 0;
  const siteId = SITES[siteIndex].id;
  for (let index = 0; index < TREASURES.length; index += 1) {
    if (TREASURES[index].site === siteId) {
      if (state.revealed[index] && !state.collected[index]) {
        total += 1;
      }
    }
  }
  return total;
}

function snapshotState(state) {
  return {
    oxygen: state.oxygen,
    current: state.current,
    score: state.score,
    ops: state.ops,
    dives: state.dives,
    scans: state.scans,
    visits: state.visits.slice(),
    revealed: state.revealed.slice(),
    collected: state.collected.slice(),
  };
}

function restoreState(state, snapshot) {
  state.oxygen = snapshot.oxygen;
  state.current = snapshot.current;
  state.score = snapshot.score;
  state.ops = snapshot.ops;
  state.dives = snapshot.dives;
  state.scans = snapshot.scans;
  state.visits = snapshot.visits.slice();
  state.revealed = snapshot.revealed.slice();
  state.collected = snapshot.collected.slice();
}

module.exports = {
  SITES, TREASURES, createState, findSite, findTreasure, usedWeight,
  visitedCount, siteState, treasureState, availableCount,
  snapshotState, restoreState,
};
