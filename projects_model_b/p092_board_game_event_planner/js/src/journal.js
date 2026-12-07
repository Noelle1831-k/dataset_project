"use strict";

function createJournal() {
  const stacks = new Map();
  const history = [];

  function stackFor(eventId) {
    if (!stacks.has(eventId)) {
      stacks.set(eventId, []);
    }
    return stacks.get(eventId);
  }

  function recordPlan(eventId, plan) {
    stackFor(eventId).push(plan);
    history.push({ action: "PLAN", eventId, seq: plan.seq });
  }

  function dropPlan(eventId, seq) {
    const stack = stackFor(eventId);
    const before = stack.length;
    const kept = stack.filter((plan) => plan.seq !== seq);
    stacks.set(eventId, kept);
    if (kept.length !== before) {
      history.push({ action: "DROP", eventId, seq });
    }
  }

  function undoPlan(eventId) {
    const stack = stackFor(eventId);
    if (stack.length === 0) {
      return null;
    }
    const plan = stack.pop();
    history.push({ action: "UNDO", eventId, seq: plan.seq });
    return plan;
  }

  function depth(eventId) {
    return stackFor(eventId).length;
  }

  return { depth, dropPlan, recordPlan, undoPlan };
}

module.exports = { createJournal };
