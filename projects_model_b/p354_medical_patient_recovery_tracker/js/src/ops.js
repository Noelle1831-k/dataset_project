"use strict";

const { makeError } = require("./lexer");
const domain = require("./domain");
const metrics = require("./metrics");

function createEngine(registry, journal) {
  function replay(events) {
    for (let index = events.length - 1; index >= 0; index -= 1) {
      const event = events[index];
      if (event.prev === null) registry.remove(event.pid);
      else registry.restore(event.prev);
    }
  }

  return {
    registry,
    register(pid, name, plan, baseline) {
      if (registry.has(pid)) throw makeError("DUP_ID");
      const patient = domain.buildPatient(pid, name, plan, baseline);
      journal.record(pid, "REGISTER", null, -1);
      registry.insert(patient);
      return "OK REGISTERED id=" + patient.pid + " score=" + domain.scoreOf(patient)
        + " status=" + patient.status;
    },
    milestone(pid, kind, points) {
      const patient = registry.requirePatient(pid);
      const snapshot = domain.clonePatient(patient);
      const slot = registry.indexOf(pid);
      const item = domain.appendMilestone(patient, kind, points);
      journal.record(pid, "MILESTONE", snapshot, slot);
      return "OK MILESTONE id=" + patient.pid + " seq=" + item.seq
        + " score=" + domain.scoreOf(patient)
        + " adherence_bps=" + domain.adherenceOf(patient);
    },
    update(pid, status) {
      const patient = registry.requirePatient(pid);
      const snapshot = domain.clonePatient(patient);
      const slot = registry.indexOf(pid);
      const oldStatus = patient.status;
      domain.applyStatus(patient, status);
      journal.record(pid, "UPDATE", snapshot, slot);
      registry.markStatus(oldStatus, patient.status);
      return "OK UPDATED id=" + patient.pid + " status=" + patient.status;
    },
    report(pid) {
      return metrics.reportLine(registry.requirePatient(pid));
    },
    rollback(pid, steps) {
      if (pid !== undefined && !registry.has(pid)) throw makeError("NOT_FOUND");
      if (journal.isEmpty() || steps <= 0) throw makeError("EMPTY");
      const events = pid === undefined ? journal.lastGlobal(steps) : journal.lastFor(pid, steps);
      if (events.length === 0) throw makeError("EMPTY");
      replay(events);
      const removed = journal.drop(events);
      registry.retally();
      if (pid !== undefined) {
        const restored = registry.get(pid);
        const score = restored ? domain.scoreOf(restored) : 0;
        return "OK ROLLBACK id=" + pid + " reverted=" + removed + " score=" + score;
      }
      return "OK ROLLBACK scope=global reverted=" + removed
        + " patients=" + registry.size();
    },
    journalSummary() {
      return "JOURNAL live=" + journal.size() + " archived=" + journal.archivedCount()
        + " patients=" + registry.size();
    },
  };
}

module.exports = { createEngine };
