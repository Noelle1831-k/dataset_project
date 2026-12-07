"use strict";
const { CliError } = require("./lexer");
function createJournal(registry) {
  const states = [registry.snapshot()];
  const entries = [];
  return {
    getDepth() { return entries.length; },
    commit(action) {
      states.push(registry.snapshot());
      entries.push(action);
      return entries.length;
    },
    rollback(steps) {
      if (steps < 1 || steps > entries.length) throw new CliError("ERR_NO_HISTORY");
      states.splice(states.length - steps, steps);
      entries.splice(entries.length - steps, steps);
      registry.restore(states[states.length - 1]);
      return entries.length;
    },
    history() { return entries.slice(); },
  };
}
module.exports = { createJournal };
