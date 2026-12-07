"use strict";

/**
 * Append-only snapshot stack. Index 0 is the empty network and every mutation
 * appends exactly one detached snapshot.
 */
function createJournal() {
  const snaps = [{ rev: 0, segs: [] }];

  function record(snap) {
    snaps.push(snap);
    return snaps.length - 1;
  }

  function depth() {
    return snaps.length - 1;
  }

  function canRewind(steps) {
    if (steps < 1) {
      return false;
    }
    return steps <= depth();
  }

  function rewind(steps) {
    const keep = snaps.length - steps;
    snaps.length = keep;
    return snaps[snaps.length - 1];
  }

  function current() {
    return snaps[snaps.length - 1];
  }

  function entries() {
    return snaps.length;
  }

  return { record, depth, canRewind, rewind, current, entries };
}

module.exports = { createJournal };
