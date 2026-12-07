"use strict";
const { applyField, cloneThreat, makeThreat, sameThreat, risk } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { fail, parseInteger } = require("./lexer");

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();
  const allowed = ["id", "severity", "confidence", "source", "category", "status"];

  function register(fields) {
    for (const key of Object.keys(fields)) if (!allowed.includes(key)) fail("syntax");
    const threat = makeThreat(fields);
    registry.add(threat);
    journal.record("add", null, cloneThreat(threat));
    return [`OK register id=${threat.id} risk=${risk(threat)}`];
  }

  function update(fields) {
    if (fields.id === undefined) fail("arg");
    const current = registry.get(fields.id);
    if (current === undefined) fail("not_found");
    if (current.status === "closed") fail("locked");
    const changes = { ...fields };
    delete changes.id;
    if (Object.keys(changes).length === 0) fail("arg");
    const updated = cloneThreat(current);
    for (const [key, value] of Object.entries(changes)) applyField(updated, key, value);
    registry.put(updated);
    if (!sameThreat(updated, current)) journal.record("update", current, cloneThreat(updated));
    return [`OK update id=${updated.id} risk=${risk(updated)}`];
  }

  function remove(fields) {
    if (Object.keys(fields).length !== 1 || fields.id === undefined) fail("arg");
    const current = registry.get(fields.id);
    if (current === undefined) fail("not_found");
    registry.remove(current.id);
    journal.record("remove", cloneThreat(current), null);
    return [`OK remove id=${current.id}`];
  }

  function rollback(fields) {
    if (Object.keys(fields).length !== 1 || fields.steps === undefined) fail("arg");
    const steps = parseInteger(fields.steps, 1, 100000);
    if (journal.count() === 0) fail("empty");
    if (steps > journal.count()) fail("range");
    for (const entry of journal.rewind(steps)) {
      if (entry.kind === "add") registry.remove(entry.after.id);
      else registry.put(cloneThreat(entry.before));
    }
    return [`OK rollback undone=${steps} threats=${registry.count()} journal=${journal.count()}`];
  }

  return { registry, journal, register, update, remove, rollback };
}

module.exports = { createEngine };
