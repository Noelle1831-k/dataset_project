"use strict";

const { DomainError, applyUpdate, makeSource, mergeSpan } = require("./domain");

function createEngine(registry, journal) {
  function register(id, title, category, pages, quality) {
    if (registry.find(id) !== null) {
      throw new DomainError("DUPLICATE");
    }
    const source = makeSource(id, title, category, pages, quality);
    journal.record(registry.snapshot());
    registry.add(source);
    return registry.bump();
  }

  function update(id, field, rawValue, decodeInt) {
    const source = registry.find(id);
    if (source === null) {
      throw new DomainError("NOT_FOUND");
    }
    const candidate = Object.assign({}, source, {
      spans: source.spans.map((span) => ({ start: span.start, end: span.end })),
    });
    applyUpdate(candidate, field, rawValue, decodeInt);
    journal.record(registry.snapshot());
    registry.replace(candidate);
    return registry.bump();
  }

  function remove(id) {
    if (registry.find(id) === null) {
      throw new DomainError("NOT_FOUND");
    }
    journal.record(registry.snapshot());
    registry.remove(id);
    return registry.bump();
  }

  function highlight(id, start, end) {
    const source = registry.find(id);
    if (source === null) {
      throw new DomainError("NOT_FOUND");
    }
    if (start < 0 || end > source.pages || start >= end) {
      throw new DomainError("DOMAIN");
    }
    const candidate = Object.assign({}, source, { spans: source.spans.slice() });
    candidate.spans = mergeSpan(candidate.spans, start, end);
    journal.record(registry.snapshot());
    registry.replace(candidate);
    const version = registry.bump();
    return { source: candidate, version };
  }

  function rollback(steps) {
    const snapshot = journal.restore(steps);
    if (snapshot === null) {
      throw new DomainError("ROLLBACK_RANGE");
    }
    registry.restore(snapshot);
    return { version: registry.version, count: registry.count() };
  }

  return { registry, journal, register, update, remove, highlight, rollback };
}

module.exports = { createEngine };
