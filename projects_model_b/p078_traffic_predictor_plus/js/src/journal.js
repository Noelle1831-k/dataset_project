"use strict";

function createJournal() {
  const entries = [];

  function record(kind, sid, before, after) {
    entries.push({
      kind,
      sid,
      before: before === null ? null : { ...before },
      after: after === null ? null : { ...after },
    });
  }

  function size() {
    return entries.length;
  }

  function empty() {
    return entries.length === 0;
  }

  function rewind(repository, count) {
    let reverted = 0;
    while (reverted < count && entries.length > 0) {
      const entry = entries.pop();
      if (entry.kind === "REGISTER") {
        if (Object.prototype.hasOwnProperty.call(repository.segments, entry.sid)) {
          repository.drop(entry.sid);
        }
      } else if (entry.before !== null) {
        repository.restore({ ...entry.before });
      }
      reverted += 1;
    }
    return reverted;
  }

  function kinds() {
    return entries.map((entry) => entry.kind);
  }

  return { record, size, empty, rewind, kinds };
}

module.exports = { createJournal };
