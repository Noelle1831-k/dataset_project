// Stateful catalog operations with validation gates and journal commits.

const { ParseError } = require("./lexer");
const { applyUpdate, buildFrame } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const metrics = require("./metrics");
const search = require("./search");

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();
  return {
    register(pairs) {
      const frame = buildFrame(pairs);
      if (registry.contains(frame.id)) throw new ParseError("CONFLICT");
      registry.put(frame);
      const version = journal.record(registry, "register");
      return [`OK REGISTERED id=${frame.id} version=${version} total=${registry.count()}`];
    },
    update(pairs) {
      if (pairs.id === undefined) throw new ParseError("ARG");
      const current = registry.get(pairs.id);
      if (current === undefined) throw new ParseError("NOT_FOUND");
      const changed = applyUpdate(current, pairs);
      registry.put(changed);
      const version = journal.record(registry, "update");
      return [`OK UPDATED id=${pairs.id} version=${version}`];
    },
    remove(pairs) {
      const keys = Object.keys(pairs);
      if (keys.length !== 1 || pairs.id === undefined) throw new ParseError("ARG");
      if (registry.get(pairs.id) === undefined) throw new ParseError("NOT_FOUND");
      registry.remove(pairs.id);
      const version = journal.record(registry, "remove");
      return [`OK REMOVED id=${pairs.id} version=${version} total=${registry.count()}`];
    },
    inspect(pairs) {
      const keys = Object.keys(pairs);
      if (keys.length !== 1 || pairs.id === undefined) throw new ParseError("ARG");
      const frame = registry.get(pairs.id);
      if (frame === undefined) throw new ParseError("NOT_FOUND");
      return [require("./domain").frameRecord(frame)];
    },
    filter(pairs) {
      const criteria = search.parseFilter(pairs);
      const frames = search.filterFrames(registry.ordered(), criteria);
      const lines = [`RESULT count=${frames.length}`];
      for (const frame of frames) lines.push(require("./domain").frameRecord(frame));
      lines.push(metrics.formatStats(frames));
      lines.push(`END count=${frames.length}`);
      return lines;
    },
    leaderboard(pairs) {
      const settings = search.parseLeaderboard(pairs);
      const ranked = search.topFrames(registry.ordered(), settings.metric, settings.top);
      const lines = ranked.map((row) =>
        `RANK position=${row.position} id=${row.frame.id} value=${row.value}`);
      lines.push(`END count=${lines.length}`);
      return lines;
    },
    rollback(pairs) {
      const keys = Object.keys(pairs);
      if (keys.length !== 1 || pairs.version === undefined) throw new ParseError("ARG");
      const target = search.decodeVersion(pairs.version);
      const version = journal.rollback(registry, target);
      if (version === undefined) throw new ParseError("NOT_FOUND");
      return [`OK ROLLED_BACK to=${target} version=${version} total=${registry.count()}`];
    },
  };
}

module.exports = { createEngine };
