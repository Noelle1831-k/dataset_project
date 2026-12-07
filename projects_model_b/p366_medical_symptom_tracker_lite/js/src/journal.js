/* Mutation journal factory with snapshot replay. */

const MAX_HISTORY = require("./domain").MAX_HISTORY;
const { restoreEntry } = require("./domain");

const ADD = "ADD";
const UPDATE = "UPDATE";
const REMOVE = "REMOVE";

function createJournal(limit) {
  const cap = limit === undefined ? MAX_HISTORY : limit;
  const records = [];
  let replayed = 0;

  function record(kind, sid, prior, priorSeq) {
    records.push({ kind, sid, prior, seq: priorSeq });
    if (records.length > cap) {
      records.shift();
    }
  }

  function size() {
    return records.length;
  }

  function peek() {
    if (records.length === 0) {
      return null;
    }
    return records[records.length - 1].kind;
  }

  function rollback(registry, count) {
    let applied = 0;
    while (applied < count && records.length > 0) {
      const frame = records.pop();
      if (frame.kind === ADD) {
        registry.remove(frame.sid);
      } else if (frame.kind === UPDATE) {
        registry.replace(restoreEntry(frame.prior), frame.seq);
      } else if (frame.kind === REMOVE) {
        registry.add(restoreEntry(frame.prior), frame.seq);
      }
      applied += 1;
    }
    replayed += applied;
    registry.counters.rollback = replayed;
    return applied;
  }

  function summary() {
    return `JOURNAL size=${records.length} limit=${cap} last=${peek() || "none"}`;
  }

  return { record, size, peek, rollback, summary };
}

module.exports = { createJournal, ADD, UPDATE, REMOVE };
