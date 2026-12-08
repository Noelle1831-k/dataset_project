// Mutation journal with snapshot retention and inverse replay.
const { protocolError } = require("./lexer");

function createJournal() {
  const entries = [];

  function record(kind, before) {
    entries.push({ kind, before });
  }

  function depth() {
    return entries.length;
  }

  function takeLast(steps) {
    if (steps < 1 || steps > entries.length) {
      throw protocolError("ARG");
    }
    const taken = [];
    for (let index = 0; index < steps; index += 1) {
      taken.push(entries.pop());
    }
    return taken;
  }

  function replay(registry, steps) {
    if (entries.length === 0) {
      throw protocolError("EMPTY");
    }
    const taken = takeLast(steps);
    for (const change of taken) {
      if (change.kind === "REGISTER") {
        registry.remove(change.before.id);
      } else if (change.kind === "UPDATE" || change.kind === "REMOVE") {
        registry.restore(change.before);
      } else {
        throw protocolError("SYNTAX");
      }
    }
    return { applied: taken.length, remaining: entries.length };
  }

  return { record, depth, takeLast, replay };
}

module.exports = { createJournal };
