"use strict";

const {
  DomainError,
  makeAthlete,
  makePerformance,
} = require("./domain");

function createRegistry() {
  const athletes = new Map();
  let nextSeq = 1;

  function lookup(athleteId) {
    const athlete = athletes.get(athleteId);
    if (athlete === undefined) {
      throw new DomainError("NOT_FOUND");
    }
    return athlete;
  }

  function registerProfile(athleteId, sport) {
    if (athletes.has(athleteId)) {
      throw new DomainError("EXISTS");
    }
    const athlete = makeAthlete(athleteId, sport);
    athletes.set(athleteId, athlete);
    return athlete;
  }

  function logPerformance(athleteId, game, score, minutes) {
    const athlete = lookup(athleteId);
    if (athlete.records.has(game)) {
      throw new DomainError("EXISTS");
    }
    const record = makePerformance(game, score, minutes, nextSeq);
    nextSeq += 1;
    athlete.records.set(game, record);
    return record;
  }

  function updatePerformance(athleteId, game, score, minutes) {
    const athlete = lookup(athleteId);
    const oldRecord = athlete.records.get(game);
    if (oldRecord === undefined) {
      throw new DomainError("NOT_FOUND");
    }
    const fresh = makePerformance(game, score, minutes, oldRecord.seq);
    athlete.records.set(game, fresh);
    return { record: fresh, oldScore: oldRecord.score, oldMinutes: oldRecord.minutes };
  }

  function removePerformance(athleteId, game) {
    const athlete = lookup(athleteId);
    const record = athlete.records.get(game);
    if (record === undefined) {
      throw new DomainError("NOT_FOUND");
    }
    athlete.records.delete(game);
    return record;
  }

  function dropAthlete(athleteId) {
    athletes.delete(athleteId);
  }

  function dropGame(athleteId, game) {
    const athlete = athletes.get(athleteId);
    if (athlete !== undefined) {
      athlete.records.delete(game);
    }
  }

  function restoreGame(athleteId, record) {
    const athlete = athletes.get(athleteId);
    if (athlete !== undefined) {
      athlete.records.set(record.game, record);
    }
  }

  function restoreValues(athleteId, game, score, minutes, seq) {
    const athlete = athletes.get(athleteId);
    if (athlete === undefined || !athlete.records.has(game)) {
      return;
    }
    athlete.records.set(game, makePerformance(game, score, minutes, seq));
  }

  return {
    athletes,
    lookup,
    find: (athleteId) => athletes.get(athleteId),
    registerProfile,
    logPerformance,
    updatePerformance,
    removePerformance,
    dropAthlete,
    dropGame,
    restoreGame,
    restoreValues,
    athleteCount: () => athletes.size,
    performanceCount: () => {
      let total = 0;
      for (const athlete of athletes.values()) {
        total += athlete.records.size;
      }
      return total;
    },
  };
}

module.exports = { createRegistry };
