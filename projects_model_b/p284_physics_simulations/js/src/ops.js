"use strict";

// Stateful mutation policies and coordinated rollback restoration.
const domain = require("./domain");
const registryModule = require("./registry");
const journalModule = require("./journal");

function createEngine() {
  const registry = registryModule.createRegistry();
  const journal = journalModule.createJournal();
  let steps = 0;
  let time = 0;

  function meta() {
    return { steps, time };
  }

  function record() {
    journal.record(registry.snapshot(), meta());
  }

  function register(body) {
    registry.ensureNew(body.ident);
    record();
    registry.add(body);
    return body;
  }

  function update(ident, changes) {
    const current = registry.get(ident);
    const revised = domain.updateBody(current, changes);
    record();
    registry.replace(revised);
    return revised;
  }

  function remove(ident) {
    const current = registry.get(ident);
    record();
    registry.remove(ident);
    return current;
  }

  function step(ticks, gravity) {
    const advanced = registry.allBodies().map((body) => {
      const nextV = body.v + gravity * ticks;
      const nextX = body.x + body.v * ticks + gravity * ticks * (ticks + 1) / 2;
      if (!Number.isInteger(nextX) || !Number.isInteger(nextV)) {
        throw domain.fail(domain.ST_RANGE, "step arithmetic");
      }
      domain.checkEvolved(nextX, nextV);
      return Object.assign({}, body, { x: nextX, v: nextV });
    });
    record();
    advanced.forEach((body) => registry.replace(body));
    steps += 1;
    time += ticks;
    return registry.count();
  }

  function rollback(count) {
    const entry = journal.rewind(count);
    registry.restore(entry.bodies);
    steps = entry.meta.steps;
    time = entry.meta.time;
    return registry.count();
  }

  return {
    registry, journal, register, update, remove, step, rollback,
    getTime: () => time,
    getSteps: () => steps,
    historySize: () => journal.size(),
  };
}

module.exports = { createEngine };
