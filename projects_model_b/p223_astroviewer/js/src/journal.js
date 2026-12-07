"use strict";

const { LexError, decodeInt, parsePairs, requireKeys } = require("./lexer");

const JOURNAL_LIMIT = 2048;
const ROLLBACK_MAX = 100;

function createJournal(registry, limit = JOURNAL_LIMIT) {
  const entries = [];

  function push(entry) {
    if (entries.length >= limit) {
      entries.shift();
    }
    entries.push(entry);
  }

  function recordInsert(oid) {
    push({ action: "ADD", oid, before: null });
  }

  function recordPatch(before) {
    push({ action: "MOD", oid: before.oid, before });
  }

  function recordDelete(before) {
    push({ action: "DEL", oid: before.oid, before });
  }

  function replay(entry) {
    if (entry.action === "ADD") {
      if (registry.get(entry.oid) !== null) {
        registry.drop(entry.oid);
      }
    } else if (entry.action === "MOD") {
      if (entry.before !== null) {
        registry.replace(entry.before);
      }
    } else if (entry.action === "DEL") {
      if (entry.before !== null && registry.get(entry.oid) === null) {
        registry.insert(entry.before);
      }
    }
  }

  function rollback(tokens) {
    const pairs = requireKeys(parsePairs(tokens, ["n"]), ["n"]);
    const steps = decodeInt(pairs.n, 1, ROLLBACK_MAX);
    if (steps > entries.length) {
      throw new LexError("ROLLBACK");
    }
    let reverted = 0;
    for (let i = 0; i < steps; i += 1) {
      replay(entries.pop());
      reverted += 1;
    }
    return ["OK ROLLBACK reverted=" + reverted + " count=" + registry.size()];
  }

  return {
    recordInsert,
    recordPatch,
    recordDelete,
    rollback,
    depth: () => entries.length,
  };
}

module.exports = { createJournal, JOURNAL_LIMIT, ROLLBACK_MAX };
