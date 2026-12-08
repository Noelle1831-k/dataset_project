"use strict";

const domain = require("./domain");
const metrics = require("./metrics");

function failure(code) {
  return { ok: false, code, lines: [] };
}

function createOperationEngine(registry, journal) {
  return {
    registry,
    journal,
    register(project) {
      if (registry.get(project.projectId) !== null) return failure("ERR EXISTS");
      journal.record(registry.all());
      registry.add(project);
      return {
        ok: true,
        code: null,
        lines: [metrics.mutationLine("REGISTER", project)],
      };
    },
    update(projectId, fieldName, value) {
      const current = registry.get(projectId);
      if (current === null) return failure("ERR NOT_FOUND");
      const updated = domain.withField(current, fieldName, value);
      journal.record(registry.all());
      registry.replace(updated);
      return {
        ok: true,
        code: null,
        lines: [metrics.mutationLine("UPDATE", updated, fieldName, value)],
      };
    },
    remove(projectId) {
      if (registry.get(projectId) === null) return failure("ERR NOT_FOUND");
      journal.record(registry.all());
      registry.remove(projectId);
      return { ok: true, code: null, lines: [`OK REMOVE id=${projectId}`] };
    },
    rollback(steps) {
      const { restore, applied } = journal.undo(steps);
      if (restore === null || applied === 0) return failure("ERR EMPTY");
      registry.replaceAll(restore);
      return {
        ok: true,
        code: null,
        lines: [metrics.rollbackLine(applied, journal.depth())],
      };
    },
  };
}

module.exports = { createOperationEngine };
