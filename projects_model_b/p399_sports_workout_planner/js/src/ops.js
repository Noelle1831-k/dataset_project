"use strict";

const { createPlan, createSession } = require("./domain");

const ALERT_STRAIN = 6000;

function createOperationEngine(registry, journal) {
  function create(planId, sport, goal, weeks, weekly) {
    if (registry.get(planId) !== undefined) {
      return { lines: ["ERR DUP_ID"] };
    }
    const plan = createPlan(planId, sport, goal, weeks, weekly);
    if (!journal.record("PLAN", planId)) {
      return { lines: ["ERR JOURNAL_FULL"] };
    }
    registry.add(plan);
    const capacity = plan.weeks * plan.weekly;
    return {
      lines: [
        "OK PLAN id=" +
          planId +
          " sport=" +
          sport +
          " goal=" +
          goal +
          " weeks=" +
          weeks +
          " weekly=" +
          weekly +
          " capacity=" +
          capacity,
      ],
    };
  }

  function log(planId, sets, reps, load, rpe) {
    const plan = registry.get(planId);
    if (plan === undefined) {
      return { lines: ["ERR NOT_FOUND"] };
    }
    if (plan.sessions.length >= plan.weeks * plan.weekly) {
      return { lines: ["ERR CAPACITY"] };
    }
    if (!journal.record("LOG", planId)) {
      return { lines: ["ERR JOURNAL_FULL"] };
    }
    const session = createSession(plan.sessions.length + 1, sets, reps, load, rpe);
    plan.sessions.push(session);
    let total = 0;
    for (const item of plan.sessions) {
      total += item.strain;
    }
    const lines = [
      "OK LOG id=" +
        planId +
        " seq=" +
        session.seq +
        " volume=" +
        session.volume +
        " strain=" +
        session.strain +
        " total=" +
        total,
    ];
    if (session.strain >= ALERT_STRAIN) {
      lines.push("ALERT HIGH_STRAIN id=" + planId + " strain=" + session.strain);
    }
    return { lines };
  }

  function adjust(planId, weekly, goal) {
    const plan = registry.get(planId);
    if (plan === undefined) {
      return { lines: ["ERR NOT_FOUND"] };
    }
    const newCapacity = plan.weeks * weekly;
    if (newCapacity < plan.sessions.length) {
      return { lines: ["ERR CAPACITY"] };
    }
    if (!journal.record("ADJUST", planId, plan.weekly, plan.goal)) {
      return { lines: ["ERR JOURNAL_FULL"] };
    }
    plan.weekly = weekly;
    plan.goal = goal;
    return {
      lines: [
        "OK ADJUST id=" +
          planId +
          " weekly=" +
          weekly +
          " goal=" +
          goal +
          " capacity=" +
          newCapacity,
      ],
    };
  }

  return { create, log, adjust };
}

module.exports = { ALERT_STRAIN, createOperationEngine };
