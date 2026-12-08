"use strict";
const domain = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function createOperationEngine(repo, journal) {
  const registry = repo || createRegistry();
  const history = journal || createJournal();
  return {
    repo: registry,
    journal: history,
    define(id, kind, width, height, fill) {
      const shape = domain.buildShape(id, kind, width, height, fill);
      if (shape === null) return { ok: false, code: "ARG" };
      if (registry.find(id) !== undefined) return { ok: false, code: "DUPLICATE" };
      history.record(registry);
      if (!registry.add(shape)) {
        history.discardLast();
        return { ok: false, code: "FULL" };
      }
      return { ok: true, message: "OK DEFINE id=" + id + " area=" + domain.areaOf(shape) };
    },
    update(id, field, value) {
      const shape = registry.find(id);
      if (shape === undefined) return { ok: false, code: "NOT_FOUND" };
      if (!domain.validateField(field) || !domain.validateValue(field, value)) {
        return { ok: false, code: "ARG" };
      }
      history.record(registry);
      if (field === "w") shape.width = value;
      else if (field === "h") shape.height = value;
      else shape.fill = value;
      return { ok: true, message: "OK UPDATE id=" + id + " field=" + field +
        " value=" + value + " area=" + domain.areaOf(shape) };
    },
    remove(id) {
      if (registry.find(id) === undefined) return { ok: false, code: "NOT_FOUND" };
      history.record(registry);
      registry.remove(id);
      return { ok: true, message: "OK REMOVE id=" + id };
    },
    rollback(steps) {
      if (!Number.isSafeInteger(steps) || steps < 1 || steps > 8) {
        return { ok: false, code: "ARG" };
      }
      if (!history.undo(registry, steps)) return { ok: false, code: "EMPTY" };
      return { ok: true, message: "OK ROLLBACK steps=" + steps };
    },
  };
}

module.exports = { createOperationEngine };
