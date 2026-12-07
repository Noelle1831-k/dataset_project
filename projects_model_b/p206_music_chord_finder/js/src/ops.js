"use strict";

const domain = require("./domain");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");
const { parseIntStrict } = require("./lexer");

function fieldLine(event) {
  return `id=${event.id} chord=${event.chord} quality=${event.quality} `
    + `beats=${event.beats} velocity=${event.velocity}`;
}

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  return {
    registry,
    journal,
    add(args) {
      const built = domain.buildEvent(args);
      if (built.error !== null) {
        return [built.error];
      }
      if (registry.contains(built.event.id)) {
        return ["ERR EXISTS"];
      }
      journal.record(registry.snapshot());
      registry.add(built.event);
      return [`OK ADD ${fieldLine(built.event)}`];
    },
    update(args) {
      if (!Object.prototype.hasOwnProperty.call(args, "id")) {
        return ["ERR ARG"];
      }
      const eventId = domain.validateNumber("id", args.id);
      if (eventId === null) {
        return ["ERR ARG"];
      }
      const base = registry.get(eventId);
      if (base === null) {
        return ["ERR NOT_FOUND"];
      }
      const patch = {};
      for (const key of Object.keys(args)) {
        if (key !== "id") {
          patch[key] = args[key];
        }
      }
      const changed = domain.applyPatch(base, patch);
      if (changed.error !== null) {
        return [changed.error];
      }
      journal.record(registry.snapshot());
      registry.replace(changed.event);
      return [`OK UPDATE ${fieldLine(changed.event)}`];
    },
    remove(args) {
      if (Object.keys(args).length !== 1 || args.id === undefined) {
        return ["ERR ARG"];
      }
      const eventId = domain.validateNumber("id", args.id);
      if (eventId === null) {
        return ["ERR ARG"];
      }
      if (!registry.contains(eventId)) {
        return ["ERR NOT_FOUND"];
      }
      journal.record(registry.snapshot());
      registry.remove(eventId);
      return [`OK REMOVE id=${eventId} count=${registry.count()}`];
    },
    inspect(args) {
      if (Object.keys(args).length !== 1 || args.id === undefined) {
        return ["ERR ARG"];
      }
      const eventId = domain.validateNumber("id", args.id);
      if (eventId === null) {
        return ["ERR ARG"];
      }
      const event = registry.get(eventId);
      return event === null ? ["ERR NOT_FOUND"] : [domain.renderEvent(event)];
    },
    rollback(args) {
      if (Object.keys(args).length !== 1 || args.steps === undefined) {
        return ["ERR ARG"];
      }
      const steps = parseIntStrict(args.steps, 1, 64);
      if (steps === null) {
        return ["ERR ARG"];
      }
      return journal.rollback(registry, steps);
    },
  };
}

module.exports = { createOperationEngine };
