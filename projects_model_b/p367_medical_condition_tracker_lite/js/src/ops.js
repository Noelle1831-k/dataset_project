"use strict";

const { MAX_SYMPTOMS, addSymptom, bandFor, buildCondition, cloneCondition } = require("./domain");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function register(id, name, severity, duration) {
    if (registry.contains(id)) {
      return { ok: false, lines: ["ERR CONFLICT"] };
    }
    if (!journal.hasCapacity()) {
      return { ok: false, lines: ["ERR RANGE"] };
    }
    const record = buildCondition(id, name, severity, duration);
    if (record === null) {
      return { ok: false, lines: ["ERR RANGE"] };
    }
    registry.insert(record);
    journal.record("REGISTER", id, null);
    const lines = [
      `OK REGISTERED id=${record.id} severity=${record.severity} duration=${record.duration} band=${bandFor(record.severity)}`,
    ];
    if (record.severity >= 7) {
      lines.push(`ALERT id=${record.id} band=HIGH severity=${record.severity}`);
    }
    return { ok: true, lines };
  }

  function update(id, severity, duration) {
    const current = registry.get(id);
    if (current === undefined) {
      return { ok: false, lines: ["ERR NOT_FOUND"] };
    }
    if (!journal.hasCapacity()) {
      return { ok: false, lines: ["ERR RANGE"] };
    }
    const updated = cloneCondition(current);
    updated.severity = severity;
    updated.duration = duration;
    updated.updates += 1;
    journal.record("UPDATE", id, current);
    registry.replace(updated);
    const band = bandFor(updated.severity);
    const lines = [
      `OK UPDATED id=${updated.id} severity=${updated.severity} duration=${updated.duration} band=${band}`,
    ];
    if (updated.severity >= 7) {
      lines.push(`ALERT id=${updated.id} band=HIGH severity=${updated.severity}`);
    }
    return { ok: true, lines };
  }

  function log(id, symptom, severity, minutes) {
    const current = registry.get(id);
    if (current === undefined) {
      return { ok: false, lines: ["ERR NOT_FOUND"] };
    }
    if (current.symptoms.length >= MAX_SYMPTOMS) {
      return { ok: false, lines: ["ERR RANGE"] };
    }
    if (!journal.hasCapacity()) {
      return { ok: false, lines: ["ERR RANGE"] };
    }
    const updated = cloneCondition(current);
    addSymptom(updated, symptom, severity, minutes);
    journal.record("LOG", id, current);
    registry.replace(updated);
    return {
      ok: true,
      lines: [`OK LOGGED id=${id} symptom=${symptom} logs=${updated.symptoms.length}`],
    };
  }

  function remove(id) {
    const current = registry.get(id);
    if (current === undefined) {
      return { ok: false, lines: ["ERR NOT_FOUND"] };
    }
    if (!journal.hasCapacity()) {
      return { ok: false, lines: ["ERR RANGE"] };
    }
    journal.record("REMOVE", id, current);
    registry.remove(id);
    return { ok: true, lines: [`OK REMOVED id=${id}`] };
  }

  function rollback(steps) {
    const error = journal.rewind(registry, steps);
    if (error !== null) {
      return { ok: false, lines: [error] };
    }
    return {
      ok: true,
      lines: [`OK ROLLBACK steps=${steps} remaining=${journal.count()} active=${registry.count()}`],
    };
  }

  return { registry, journal, register, update, log, remove, rollback };
}

module.exports = { createEngine };
