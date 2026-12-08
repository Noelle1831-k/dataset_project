'use strict';

/** Stateful texture operations, policy rules and journal-driven rollback. */

const { applyFields, buildTexture } = require('./domain');
const { createJournal } = require('./journal');
const { createRegistry } = require('./registry');
const { decodeInt, isIdent } = require('./lexer');

const MUTABLE_FIELDS = ['seed', 'scale', 'octaves', 'contrast', 'blend', 'tiling'];

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();
  const counts = { define: 0, update: 0, remove: 0, rollback: 0 };

  function requireId(fields) {
    if (!Object.prototype.hasOwnProperty.call(fields, 'id')) {
      return { tid: null, err: 'SYNTAX' };
    }
    if (!isIdent(fields.id)) {
      return { tid: null, err: 'ARG' };
    }
    return { tid: fields.id, err: null };
  }

  function define(fields) {
    const probe = requireId(fields);
    if (probe.err !== null) {
      return probe.err;
    }
    if (registry.has(probe.tid)) {
      return 'DUPLICATE';
    }
    const built = buildTexture(probe.tid, fields);
    if (built.err !== null) {
      return built.err;
    }
    journal.push('DEFINE', registry.snapshot());
    registry.add(built.tex);
    registry.bump('define');
    counts.define += 1;
    return null;
  }

  function update(fields) {
    const probe = requireId(fields);
    if (probe.err !== null) {
      return probe.err;
    }
    const patched = MUTABLE_FIELDS.filter((key) => Object.prototype.hasOwnProperty.call(fields, key));
    if (patched.length === 0) {
      return 'ARG';
    }
    const current = registry.get(probe.tid);
    if (current === undefined) {
      return 'NOT_FOUND';
    }
    const result = applyFields(current, fields);
    if (result.err !== null) {
      return result.err;
    }
    journal.push('UPDATE', registry.snapshot());
    registry.replace(result.tex);
    registry.bump('update');
    counts.update += 1;
    return null;
  }

  function remove(fields) {
    const probe = requireId(fields);
    if (probe.err !== null) {
      return probe.err;
    }
    if (registry.get(probe.tid) === undefined) {
      return 'NOT_FOUND';
    }
    journal.push('REMOVE', registry.snapshot());
    registry.remove(probe.tid);
    registry.bump('remove');
    counts.remove += 1;
    return null;
  }

  function rollback(fields) {
    if (!Object.prototype.hasOwnProperty.call(fields, 'steps')) {
      return 'SYNTAX';
    }
    const decoded = decodeInt('steps', fields.steps);
    if (decoded.err !== null) {
      return decoded.err;
    }
    if (decoded.value > journal.depth()) {
      return 'ROLLBACK';
    }
    const snapshot = journal.rollback(decoded.value);
    if (snapshot === null) {
      return 'ROLLBACK';
    }
    registry.restore(snapshot);
    counts.rollback += 1;
    return null;
  }

  function history() {
    return {
      depth: journal.depth(),
      define: counts.define,
      update: counts.update,
      remove: counts.remove,
      rollback: counts.rollback,
    };
  }

  return { counts, define, history, journal, registry, remove, rollback, update };
}

module.exports = { MUTABLE_FIELDS, createEngine };
