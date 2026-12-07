"use strict";

const domain = require("./domain");
const lex = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");

function createEngine(registry, journal) {
  function applyAdd(args) {
    const exercise = domain.buildExercise(args);
    if (registry.exercises.has(exercise.exId)) throw new domain.DomainError("DUP");
    journal.record();
    const total = registry.addExercise(exercise);
    return ["OK ADD id=" + exercise.exId + " total=" + total];
  }

  function applyUpdate(args) {
    const patch = domain.buildUpdate(args);
    if (!registry.exercises.has(patch.exId)) throw new domain.DomainError("NOTFOUND");
    journal.record();
    const saved = registry.updateExercise(patch.exId, patch);
    return ["OK UPDATE id=" + saved.exId + " minutes=" + saved.minutes
      + " intensity=" + saved.intensity];
  }

  function applyProfile(args) {
    const profile = domain.buildProfile(args);
    journal.record();
    registry.putProfile(profile);
    return ["OK PROFILE uid=" + profile.uid + " level=" + profile.level
      + " goal=" + profile.goal + " budget=" + profile.minutes];
  }

  function applyGen(args) {
    const uid = lex.parseId(args[0]);
    const rid = lex.parseId(args[1]);
    if (uid === undefined || rid === undefined) throw new domain.DomainError("TYPE");
    const profile = registry.getProfile(uid);
    if (registry.routines.has(rid)) throw new domain.DomainError("DUP");
    const routine = domain.buildRoutine(rid, profile, Array.from(registry.exercises.values()));
    journal.record();
    registry.addRoutine(routine);
    return ["OK GEN rid=" + routine.rid + " uid=" + routine.uid
      + " entries=" + routine.entries.length + " minutes=" + routine.minutes
      + " load=" + routine.load + " focus=" + routine.focus];
  }

  function applyFilter(args) {
    return metrics.renderFilter(search.filterExercises(registry, args));
  }

  function applyLog(args) {
    const log = domain.buildLogArgs(args);
    const profile = registry.getProfile(log.uid);
    const routine = registry.getRoutine(log.rid);
    if (routine.uid !== log.uid) throw new domain.DomainError("MISMATCH");
    const score = metrics.scoreFor(log.minutes, log.effort, routine.minutes);
    journal.record();
    registry.addLog({ uid: log.uid, rid: log.rid, minutes: log.minutes,
      effort: log.effort, score });
    return ["OK LOG uid=" + log.uid + " rid=" + log.rid + " score=" + score
      + " total=" + registry.logCount()];
  }

  function applyReport(args) {
    const uid = lex.parseId(args[0]);
    if (uid === undefined) throw new domain.DomainError("TYPE");
    return [metrics.renderReport(metrics.summarize(registry, uid))];
  }

  function applyLeaderboard(args) {
    const ranked = search.leaderboardRows(registry, args);
    return metrics.renderLeaderboard(ranked.rows);
  }

  function applyRollback(args) {
    const parsed = lex.parseIntToken(args[0]);
    if (!parsed.ok) throw new domain.DomainError("TYPE");
    if (!lex.inRange(parsed.value, 1, 50)) throw new domain.DomainError("RANGE");
    if (!journal.canUndo(parsed.value)) throw new domain.DomainError("RANGE");
    const remaining = journal.undo(parsed.value);
    return ["OK ROLLBACK restored=" + parsed.value + " depth=" + remaining];
  }

  return { applyAdd, applyUpdate, applyProfile, applyGen, applyFilter,
    applyLog, applyReport, applyLeaderboard, applyRollback };
}

module.exports = { createEngine };
