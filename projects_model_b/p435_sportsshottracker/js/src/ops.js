"use strict";

const {
  LexError, checkKeys, decodeChoice, decodeId, decodeInt, optional, requireKey,
} = require("./lexer");
const { OUTCOMES, SHOT_TYPES, SPORTS, buildAthlete, buildShot, isMade } = require("./domain");

const ALERT_MIN_ATTEMPTS = 5;
const HOT_ACC_BPS = 4000;
const COLD_ACC_BPS = 3500;
const STREAK_LENGTH = 3;

function createOperationEngine(registry, journal) {
  // Applies validated mutations and derives athlete alert codes.

  function register(args) {
    // Add a new athlete after uniqueness and vocabulary checks.
    checkKeys(args, ["id", "name", "sport"]);
    const athleteId = decodeId(requireKey(args, "id"));
    const name = decodeId(requireKey(args, "name"));
    const sport = decodeChoice(requireKey(args, "sport"), SPORTS);
    if (registry.hasAthlete(athleteId)) {
      throw new LexError("DUP_ID");
    }
    journal.record("REGISTER", registry.snapshot());
    registry.addAthlete(buildAthlete(athleteId, name, sport));
    return { id: athleteId, name, sport };
  }

  function log(args) {
    // Append a validated shot to the athlete's log.
    checkKeys(args, ["shot", "athlete", "type", "dist", "outcome"]);
    const shotId = decodeInt(requireKey(args, "shot"), 1, 1000000);
    const athleteId = decodeId(requireKey(args, "athlete"));
    const shotType = decodeChoice(requireKey(args, "type"), SHOT_TYPES);
    const dist = decodeInt(requireKey(args, "dist"), 0, 9999);
    const outcome = decodeChoice(requireKey(args, "outcome"), OUTCOMES);
    if (registry.getShot(shotId) !== undefined) {
      throw new LexError("DUP_SHOT");
    }
    if (!registry.hasAthlete(athleteId)) {
      throw new LexError("NO_ATHLETE");
    }
    journal.record("LOG", registry.snapshot());
    registry.addShot(buildShot(shotId, athleteId, shotType, dist, outcome));
    return { shot: shotId, athlete: athleteId, dist, outcome };
  }

  function update(args) {
    // Mutate an existing shot's distance and/or outcome.
    checkKeys(args, ["shot", "dist", "outcome"]);
    const shotId = decodeInt(requireKey(args, "shot"), 1, 1000000);
    const shot = registry.getShot(shotId);
    if (shot === undefined) {
      throw new LexError("NO_SHOT");
    }
    const rawDist = optional(args, "dist");
    const rawOutcome = optional(args, "outcome");
    if (rawDist === undefined && rawOutcome === undefined) {
      throw new LexError("BAD_ARG");
    }
    const dist = rawDist === undefined ? shot.dist : decodeInt(rawDist, 0, 9999);
    const outcome = rawOutcome === undefined ? shot.outcome : decodeChoice(rawOutcome, OUTCOMES);
    journal.record("UPDATE", registry.snapshot());
    registry.replaceShot(buildShot(shotId, shot.athleteId, shot.shotType, dist, outcome));
    return { shot: shotId, dist, outcome };
  }

  function remove(args) {
    // Delete a shot and report the owning athlete.
    checkKeys(args, ["shot"]);
    const shotId = decodeInt(requireKey(args, "shot"), 1, 1000000);
    const shot = registry.getShot(shotId);
    if (shot === undefined) {
      throw new LexError("NO_SHOT");
    }
    journal.record("REMOVE", registry.snapshot());
    registry.removeShot(shotId);
    return { shot: shotId, athlete: shot.athleteId };
  }

  function rollback(args) {
    // Replay the recorded snapshot n mutations back.
    checkKeys(args, ["steps"]);
    const steps = decodeInt(requireKey(args, "steps"), 1, 64);
    return journal.rollback(steps, registry);
  }

  function alertFor(athleteId) {
    // Derive the HOT_STREAK / COLD / none policy code.
    const shots = registry.shotsFor(athleteId);
    const attempts = shots.length;
    if (attempts < ALERT_MIN_ATTEMPTS) {
      return "none";
    }
    let made = 0;
    for (const shot of shots) {
      if (isMade(shot)) {
        made += 1;
      }
    }
    const accBps = Math.floor((made * 10000) / attempts);
    let streak = 0;
    for (let i = shots.length - 1; i >= 0; i -= 1) {
      if (!isMade(shots[i])) {
        break;
      }
      streak += 1;
    }
    if (streak >= STREAK_LENGTH && accBps >= HOT_ACC_BPS) {
      return "HOT_STREAK";
    }
    if (accBps < COLD_ACC_BPS) {
      return "COLD";
    }
    return "none";
  }

  return { registry, journal, register, log, update, remove, rollback, alertFor };
}

module.exports = { createOperationEngine };
