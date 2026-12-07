"use strict";

const domain = require("./domain");

function createJournal() {
  const entries = [];

  function record(verb, pid, state) {
    entries.push({ verb, pid, state });
  }

  function depth() {
    return entries.length;
  }

  function lastVerbs(count) {
    const start = Math.max(0, entries.length - count);
    return entries.slice(start).map((entry) => entry.verb + ":" + entry.pid);
  }

  function rollback(count) {
    if (count < 1 || count > entries.length) {
      return null;
    }
    const anchor = entries.length - count;
    const state = entries[anchor].state;
    entries.splice(anchor);
    return state.map((project) => domain.cloneProject(project));
  }

  return { record, depth, lastVerbs, rollback };
}

module.exports = { createJournal };
