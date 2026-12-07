"use strict";

const { buildElement, validatePatch } = require("./domain");
const { createJournal, restoreInto } = require("./journal");
const { parseFields, parseInteger, validId } = require("./lexer");
const { createRegistry } = require("./registry");

function createOperationEngine() {
  const repository = createRegistry();
  const journal = createJournal();

  function register(tokens) {
    const decoded = parseFields(tokens, ["id", "name", "kind", "tag", "weight"]);
    if (!decoded.ok) return [decoded.error];
    const built = buildElement(decoded.fields);
    if (!built.ok) return [built.error];
    if (!repository.add(built.element)) return ["ERR EXISTS"];
    journal.record(repository);
    return ["OK REGISTER " + built.element.id];
  }

  function update(tokens) {
    const decoded = parseFields(tokens, ["id", "name", "kind", "tag", "weight"]);
    if (!decoded.ok) return [decoded.error];
    const ident = decoded.fields.id;
    if (ident === undefined || !validId(ident)) return ["ERR ARG"];
    const target = repository.getItem(ident);
    if (target === undefined) return ["ERR NOT_FOUND"];
    const patch = { ...decoded.fields };
    delete patch.id;
    const error = validatePatch(patch);
    if (error !== null) return [error];
    repository.replace({ ...target, ...patch });
    journal.record(repository);
    return ["OK UPDATE " + ident];
  }

  function remove(tokens) {
    const decoded = parseFields(tokens, ["id"]);
    if (!decoded.ok) return [decoded.error];
    const ident = decoded.fields.id;
    if (ident === undefined || !validId(ident)) return ["ERR ARG"];
    if (!repository.remove(ident)) return ["ERR NOT_FOUND"];
    journal.record(repository);
    return ["OK REMOVE " + ident];
  }

  function rollback(tokens) {
    const decoded = parseFields(tokens, ["n"]);
    if (!decoded.ok || decoded.fields.n === undefined) return ["ERR ARG"];
    const parsed = parseInteger(decoded.fields.n, 1, 1000000);
    if (!parsed.ok) return [parsed.error];
    const result = journal.rollback(parsed.value);
    if (!result.ok) return [result.error];
    restoreInto(repository, result.state);
    return ["OK ROLLBACK " + String(parsed.value)];
  }

  return { repository, journal, register, update, remove, rollback };
}

module.exports = { createOperationEngine };
