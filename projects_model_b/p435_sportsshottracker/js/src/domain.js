"use strict";

const SPORTS = ["basketball", "hockey", "soccer"];
const SHOT_TYPES = ["two", "three", "free", "lateral", "penalty"];
const OUTCOMES = ["made", "missed"];
const ZONES = ["rim", "short", "mid", "long", "deep"];
const MADE = "made";
const MISSED = "missed";
const ZONE_SPAN = 150;

function buildAthlete(athleteId, name, sport) {
  // Construct a validated athlete entity.
  if (!SPORTS.includes(sport)) {
    throw new Error("sport");
  }
  return { athleteId, name, sport };
}

function buildShot(shotId, athleteId, shotType, dist, outcome) {
  // Construct a validated shot entity with an explicit outcome.
  if (!SHOT_TYPES.includes(shotType) || !OUTCOMES.includes(outcome)) {
    throw new Error("vocabulary");
  }
  if (dist < 0 || dist > 9999) {
    throw new Error("dist");
  }
  return { shotId, athleteId, shotType, dist, outcome };
}

function zoneIndex(dist) {
  // Map a distance onto the five fixed hot-zone bands.
  let index = Math.floor(dist / ZONE_SPAN);
  if (index > 4) {
    index = 4;
  }
  return index;
}

function zoneOf(dist) {
  // Return the canonical hot-zone name for a distance.
  return ZONES[zoneIndex(dist)];
}

function isMade(shot) {
  // Tell whether a shot entity counts as a made attempt.
  return shot.outcome === MADE;
}

function shotSignature(shot) {
  // Compact deterministic rendering of a shot entity.
  return (
    "shot=" + shot.shotId + " athlete=" + shot.athleteId +
    " type=" + shot.shotType + " dist=" + shot.dist + " outcome=" + shot.outcome
  );
}

module.exports = {
  SPORTS,
  SHOT_TYPES,
  OUTCOMES,
  ZONES,
  MADE,
  MISSED,
  buildAthlete,
  buildShot,
  zoneIndex,
  zoneOf,
  isMade,
  shotSignature,
};
