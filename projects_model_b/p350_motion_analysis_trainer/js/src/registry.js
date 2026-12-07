"use strict";

const { DomainError, appendSample } = require("./domain");

function createRegistry() {
  // The Map keeps identifier lookup O(1) while ordering stays explicit.
  const athletes = new Map();
  let sampleTotal = 0;

  function has(aid) {
    return athletes.has(aid);
  }

  function get(aid) {
    if (!athletes.has(aid)) {
      throw new DomainError("NO_ATHLETE");
    }
    return athletes.get(aid);
  }

  function add(athlete) {
    if (athletes.has(athlete.aid)) {
      throw new DomainError("DUP_ID");
    }
    athletes.set(athlete.aid, athlete);
    return athlete;
  }

  function storeSample(athlete, tick, joint, angle) {
    const accuracy = appendSample(athlete, tick, joint, angle);
    sampleTotal += 1;
    return accuracy;
  }

  function size() {
    return athletes.size;
  }

  function scoredCount() {
    let count = 0;
    athletes.forEach((athlete) => {
      if (athlete.samples.length > 0) {
        count += 1;
      }
    });
    return count;
  }

  function orderedIds() {
    return Array.from(athletes.keys()).sort();
  }

  function allAthletes() {
    return orderedIds().map((aid) => athletes.get(aid));
  }

  function empty() {
    return athletes.size === 0;
  }

  function sampleCount() {
    return sampleTotal;
  }

  return { has, get, add, storeSample, size, scoredCount, orderedIds, allAthletes, empty, sampleCount };
}

module.exports = { createRegistry };
