"use strict";

const { buildItem, cloneItem, LIMITS, validatePatch, PATCH_KEYS } = require("./domain");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");
const { decodeId, decodeInt, hasKey, protocolError, requireKeys } = require("./lexer");

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal(LIMITS.capacity);
  let clock = 0;

  function rejectExtras(pairs, allowed) {
    for (const key of Object.keys(pairs)) {
      if (allowed.indexOf(key) < 0) {
        throw protocolError("BAD_ARG");
      }
    }
  }

  function register(pairs) {
    const item = buildItem(pairs, registry.nextSequence());
    if (registry.has(item.id)) {
      throw protocolError("DUP_ID");
    }
    if (registry.size() >= LIMITS.capacity) {
      throw protocolError("CAPACITY");
    }
    registry.insert(item);
    journal.recordCreate(item);
    return ["OK REGISTER id=" + item.id + " total=" + registry.size()];
  }

  function update(pairs) {
    const patch = validatePatch(pairs);
    const id = decodeId(pairs.id);
    const current = registry.get(id);
    if (current === undefined) {
      throw protocolError("NOT_FOUND");
    }
    const fresh = cloneItem(current);
    for (const key of PATCH_KEYS) {
      if (hasKey(patch, key)) {
        fresh[key] = patch[key];
      }
    }
    journal.recordUpdate(id, current);
    registry.insert(fresh);
    return ["OK UPDATE id=" + id + " qty=" + fresh.qty + " value=" + fresh.value + " expires=" + fresh.expires];
  }

  function remove(pairs) {
    requireKeys(pairs, ["id"]);
    rejectExtras(pairs, ["id"]);
    const id = decodeId(pairs.id);
    const current = registry.get(id);
    if (current === undefined) {
      throw protocolError("NOT_FOUND");
    }
    journal.recordRemove(current);
    registry.remove(id);
    return ["OK REMOVE id=" + id + " total=" + registry.size()];
  }

  function tick(pairs) {
    requireKeys(pairs, ["n"]);
    rejectExtras(pairs, ["n"]);
    const step = decodeInt(pairs.n, 0, LIMITS.clockMax);
    if (clock + step > LIMITS.clockMax) {
      throw protocolError("BAD_ARG");
    }
    clock += step;
    return ["OK TICK now=" + clock];
  }

  function rollback(pairs) {
    requireKeys(pairs, ["n"]);
    rejectExtras(pairs, ["n"]);
    const count = decodeInt(pairs.n, 1, LIMITS.capacity);
    const applied = journal.revert(registry, count);
    return ["OK ROLLBACK n=" + applied + " total=" + registry.size()];
  }

  return {
    register,
    update,
    remove,
    tick,
    rollback,
    registry,
    journal,
    getClock: () => clock,
  };
}

module.exports = { createEngine };
