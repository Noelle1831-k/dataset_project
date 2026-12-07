"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");

function createEngine(registry, journal) {
  function commit(action) {
    journal.record(registry);
    return action();
  }

  function define(args) {
    const bad = lexer.requireKeys(args,
      ["ex", "condition", "level", "reps", "hold", "impact", "name"],
      ["ex", "condition", "level", "reps", "hold", "impact"]);
    if (bad) return bad;
    const ex = lexer.readId(args, "ex", true);
    const condition = lexer.readId(args, "condition", true);
    if (ex.error || condition.error) return ex.error || condition.error;
    const level = lexer.parseIntArg(args, "level", true, 0, 1, 5);
    const reps = lexer.parseIntArg(args, "reps", true, 0, 1, 50);
    const hold = lexer.parseIntArg(args, "hold", true, 0, 0, 60);
    const impact = lexer.parseIntArg(args, "impact", true, 0, 0, 100);
    if (level.error || reps.error || hold.error || impact.error) {
      return level.error || reps.error || hold.error || impact.error;
    }
    const name = lexer.readId(args, "name", false);
    if (name.error) return name.error;
    if (registry.getExercise(ex.value) !== null) return "ERR DUPLICATE";
    const item = domain.makeExercise(ex.value, name.value, condition.value,
      level.value, reps.value, hold.value, impact.value);
    if (item === null) return "ERR ARG";
    commit(() => registry.addExercise(item));
    return "OK DEFINED ex=" + ex.value;
  }

  function enroll(args) {
    const bad = lexer.requireKeys(args, ["patient", "ex", "days", "goal"],
      ["patient", "ex", "days", "goal"]);
    if (bad) return bad;
    const patient = lexer.readId(args, "patient", true);
    const ex = lexer.readId(args, "ex", true);
    const days = lexer.parseIntArg(args, "days", true, 0, 1, 90);
    const goal = lexer.parseIntArg(args, "goal", true, 0, 1, 50);
    if (patient.error || ex.error || days.error || goal.error) {
      return patient.error || ex.error || days.error || goal.error;
    }
    if (registry.getExercise(ex.value) === null) return "ERR NOT_FOUND";
    if (registry.getPlan(patient.value) !== null) return "ERR STATE";
    const plan = { patient: patient.value, exId: ex.value, days: days.value,
      goal: goal.value };
    commit(() => registry.addPlan(plan));
    return "OK ENROLLED patient=" + patient.value + " ex=" + ex.value;
  }

  function log(args) {
    const bad = lexer.requireKeys(args,
      ["patient", "ex", "reps", "pain", "adherence"],
      ["patient", "ex", "reps", "pain", "adherence"]);
    if (bad) return bad;
    const patient = lexer.readId(args, "patient", true);
    const ex = lexer.readId(args, "ex", true);
    const reps = lexer.parseIntArg(args, "reps", true, 0, 0, 200);
    const pain = lexer.parseIntArg(args, "pain", true, 0, 0, 10);
    const adherence = lexer.parseIntArg(args, "adherence", true, 0, 0, 100);
    if (patient.error || ex.error || reps.error || pain.error ||
        adherence.error) {
      return patient.error || ex.error || reps.error || pain.error ||
        adherence.error;
    }
    const plan = registry.getPlan(patient.value);
    if (plan === null) return "ERR NOT_FOUND";
    if (plan.exId !== ex.value) return "ERR STATE";
    const item = { patient: patient.value, exId: ex.value, reps: reps.value,
      pain: pain.value, adherence: adherence.value };
    if (domain.sessionStatus(item.reps, item.pain, item.adherence) ===
        domain.STATUS.BAD_ARG) return "ERR ARG";
    commit(() => registry.addSession(item));
    return "OK LOGGED patient=" + patient.value + " sessions=" +
      registry.sessionsFor(patient.value).length;
  }

  function alertsFor(patient) {
    const stats = metrics.evaluateMetrics(registry, patient);
    if (stats === null || Object.keys(stats).length === 0) return [];
    const codes = [];
    if (stats.painTenths >= 70) codes.push(domain.ALERT_PAIN);
    if (stats.adherence < 60) codes.push(domain.ALERT_ADHERENCE);
    if (stats.completion < 50) codes.push(domain.ALERT_COMPLETION);
    return codes;
  }

  return { registry, journal, define, enroll, log, alertsFor };
}

module.exports = { createEngine };
