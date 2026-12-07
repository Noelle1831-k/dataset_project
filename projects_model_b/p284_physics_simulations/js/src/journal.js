"use strict";

// Transaction history with complete snapshots and bounded rewind.
const domain = require("./domain");

function createJournal(capacity) {
  const limit = capacity === undefined ? domain.HISTORY_LIMIT : capacity;
  const entries = [];

  function record(bodies, meta) {
    entries.push({ bodies: bodies.slice(), meta: Object.assign({}, meta) });
    if (entries.length > limit) {
      entries.shift();
    }
  }

  function rewind(count) {
    if (!Number.isInteger(count) || count < 1 || count > domain.HISTORY_LIMIT) {
      throw domain.fail(domain.ST_BAD_ARG, "bad rollback count");
    }
    if (count > entries.length) {
      throw domain.fail(domain.ST_EMPTY, "journal empty");
    }
    const index = entries.length - count;
    const entry = entries[index];
    entries.splice(index);
    return entry;
  }

  return { record, rewind, size: () => entries.length };
}

module.exports = { createJournal };
