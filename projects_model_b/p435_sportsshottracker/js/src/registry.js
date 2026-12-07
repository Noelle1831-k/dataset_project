"use strict";

function createRegistry() {
  // Dictionary-backed store with insertion-ordered Map indexes.
  const athletes = new Map();
  const shots = new Map();
  let logSeq = 0;

  function countAthletes() {
    return athletes.size;
  }

  function countShots() {
    return shots.size;
  }

  function addAthlete(athlete) {
    athletes.set(athlete.athleteId, athlete);
  }

  function getAthlete(athleteId) {
    return athletes.get(athleteId);
  }

  function hasAthlete(athleteId) {
    return athletes.has(athleteId);
  }

  function addShot(shot) {
    shots.set(shot.shotId, shot);
    logSeq += 1;
  }

  function getShot(shotId) {
    return shots.get(shotId);
  }

  function removeShot(shotId) {
    const shot = shots.get(shotId);
    if (shot === undefined) {
      return undefined;
    }
    shots.delete(shotId);
    return shot;
  }

  function replaceShot(shot) {
    shots.set(shot.shotId, shot);
  }

  function shotsFor(athleteId) {
    // All shots of one athlete in logging order.
    const found = [];
    for (const shot of shots.values()) {
      if (shot.athleteId === athleteId) {
        found.push(shot);
      }
    }
    return found;
  }

  function allAthletes() {
    // Every registered athlete in registration order.
    return Array.from(athletes.values());
  }

  function allShots() {
    return Array.from(shots.values());
  }

  function snapshot() {
    // Capture reference-safe copies of both entity indexes.
    return { athletes: new Map(athletes), shots: new Map(shots) };
  }

  function load(state) {
    // Restore a previously captured snapshot verbatim.
    athletes.clear();
    shots.clear();
    for (const [key, value] of state.athletes) {
      athletes.set(key, value);
    }
    for (const [key, value] of state.shots) {
      shots.set(key, value);
    }
  }

  return {
    countAthletes,
    countShots,
    addAthlete,
    getAthlete,
    hasAthlete,
    addShot,
    getShot,
    removeShot,
    replaceShot,
    shotsFor,
    allAthletes,
    allShots,
    snapshot,
    load,
  };
}

module.exports = { createRegistry };
