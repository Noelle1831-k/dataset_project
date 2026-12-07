"use strict";

const { restoreExperience } = require("./domain");

function createJournal() {
  // Append-only history of reversible catalog mutations.
  const entries = [];
  let recorded = 0;

  function record(kind, ident, payload = null) {
    entries.push({ kind, ident, payload });
    recorded += 1;
  }

  function depth() {
    return entries.length;
  }

  function revert(repo, entry) {
    const exp = repo.get(entry.ident);
    if (entry.kind === "REGISTER") {
      repo.remove(entry.ident);
      return;
    }
    if (entry.kind === "REMOVE") {
      repo.add(restoreExperience(entry.payload));
      return;
    }
    if (exp === null) {
      return;
    }
    if (entry.kind === "UPDATE") {
      const [cost, slots, status, duration] = entry.payload;
      exp.cost = cost;
      exp.slots = slots;
      exp.status = status;
      exp.duration = duration;
    } else if (entry.kind === "BOOK") {
      exp.slots += entry.payload.guests;
      exp.revenue -= entry.payload.total;
      exp.bookings -= 1;
    } else if (entry.kind === "REVIEW") {
      exp.ratingSum -= entry.payload;
      exp.ratingCount -= 1;
    }
  }

  function undo(repo, count) {
    // Revert newest-first; report -1 when the requested depth is unavailable.
    if (count < 1 || count > entries.length) {
      return -1;
    }
    let done = 0;
    while (done < count) {
      const entry = entries.pop();
      revert(repo, entry);
      done += 1;
    }
    return done;
  }

  function history() {
    return entries.slice();
  }

  function recordedCount() {
    return recorded;
  }

  return { record, depth, undo, history, recordedCount };
}

module.exports = { createJournal };
