"use strict";

const { buildProfile, alertLine } = require("./domain");

function createOperationEngine(repository, journal) {
  function register(args) {
    const profile = buildProfile(args.id, args.cpu, args.mem, args.io, args.calls);
    if (!repository.register(profile)) return ["ERR DUPLICATE"];
    journal.recordRegister(profile.id);
    const lines = [`OK REGISTER id=${profile.id}`];
    const alert = alertLine(profile);
    if (alert !== null) lines.push(alert);
    return lines;
  }

  function update(args) {
    const before = repository.get(args.id);
    if (before === undefined) return ["ERR NOT_FOUND"];
    const after = before.withMetric(args.field, args.value);
    repository.replace(after);
    journal.recordUpdate(before);
    const lines = [`OK UPDATE id=${after.id} ${args.field}=${args.value}`];
    const alert = alertLine(after);
    if (alert !== null) lines.push(alert);
    return lines;
  }

  function remove(args) {
    const before = repository.remove(args.id);
    if (before === undefined) return ["ERR NOT_FOUND"];
    journal.recordRemove(before);
    return [`OK REMOVE id=${before.id}`];
  }

  function rollback(args) {
    const undone = journal.undo(repository, args.steps);
    return [`OK ROLLBACK undone=${undone} remaining=${journal.remaining()}`];
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperationEngine };
