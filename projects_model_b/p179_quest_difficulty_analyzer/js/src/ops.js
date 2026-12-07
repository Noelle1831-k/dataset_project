'use strict';

const { buildQuest } = require('./domain');
const { createJournal, REGISTER, UPDATE, REMOVE } = require('./journal');
const { createRegistry } = require('./registry');
const { isIdentifier, boundedInteger } = require('./lexer');

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function fail(code) {
    return { ok: false, code };
  }

  function register(fields) {
    if (fields.length !== 6) return fail('SYNTAX');
    const qid = fields[0];
    if (!isIdentifier(qid)) return fail('ID');
    const values = [
      boundedInteger(fields[1], 1, 100),
      boundedInteger(fields[2], 0, 1000),
      boundedInteger(fields[3], 0, 10),
      boundedInteger(fields[4], 1, 1440),
      boundedInteger(fields[5], 0, 100),
    ];
    if (values.some((value) => value === null)) return fail('ARG');
    if (registry.contains(qid)) return fail('DUPLICATE');
    const built = buildQuest(qid, values[0], values[1], values[2], values[3], values[4]);
    if (!built.ok) return fail('ARG');
    registry.put(built.quest);
    journal.record(REGISTER, null, built.quest);
    return { ok: true, quest: built.quest };
  }

  function update(fields) {
    if (fields.length !== 4) return fail('SYNTAX');
    const qid = fields[0];
    if (!isIdentifier(qid)) return fail('ID');
    const values = [
      boundedInteger(fields[1], 0, 1000),
      boundedInteger(fields[2], 0, 10),
      boundedInteger(fields[3], 1, 1440),
    ];
    if (values.some((value) => value === null)) return fail('ARG');
    const current = registry.get(qid);
    if (current === undefined) return fail('NOT_FOUND');
    const updated = current.withDynamic(values[0], values[1], values[2]);
    registry.put(updated);
    journal.record(UPDATE, current, updated);
    return { ok: true, quest: updated };
  }

  function remove(fields) {
    if (fields.length !== 1) return fail('SYNTAX');
    const qid = fields[0];
    if (!isIdentifier(qid)) return fail('ID');
    const current = registry.get(qid);
    if (current === undefined) return fail('NOT_FOUND');
    registry.remove(qid);
    journal.record(REMOVE, current, null);
    return { ok: true, quest: current };
  }

  function evaluate(fields) {
    if (fields.length !== 1) return fail('SYNTAX');
    const qid = fields[0];
    if (!isIdentifier(qid)) return fail('ID');
    const quest = registry.get(qid);
    if (quest === undefined) return fail('NOT_FOUND');
    return { ok: true, quest, alert: quest.score() >= 4500 };
  }

  function rollback(fields) {
    if (fields.length !== 1) return fail('SYNTAX');
    const step = boundedInteger(fields[0], 1, 64);
    if (step === null) return fail('ARG');
    if (step > journal.available()) return fail('NO_HISTORY');
    for (let index = 0; index < step; index += 1) {
      journal.undoLast(registry);
    }
    return { ok: true, undone: step };
  }

  return { registry, journal, register, update, remove, evaluate, rollback };
}

module.exports = { createOperationEngine };
