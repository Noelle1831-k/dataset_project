'use strict';

const REGISTER = 'REGISTER';
const UPDATE = 'UPDATE';
const REMOVE = 'REMOVE';

function createJournal(limit = 64) {
  const entries = [];

  function record(kind, before, after) {
    const qid = after === null ? before.qid : after.qid;
    entries.push({ kind, qid, before, after });
    if (entries.length > limit) {
      entries.shift();
    }
  }

  function available() {
    return entries.length;
  }

  function undoLast(registry) {
    if (entries.length === 0) {
      return false;
    }
    const entry = entries.pop();
    if (entry.before === null) {
      registry.remove(entry.qid);
    } else {
      registry.put(entry.before);
    }
    return true;
  }

  function recent(amount) {
    if (amount <= 0) return [];
    return entries.slice(-amount);
  }

  return { record, available, undoLast, recent };
}

module.exports = { REGISTER, UPDATE, REMOVE, createJournal };
