"use strict";

const { CommandError, makeRival, noteRun, parseRun, parseUpdate } = require("./domain.js");
const { createJournal } = require("./journal.js");
const { requireExact, parseIntStrict } = require("./lexer.js");
const { createRegistry } = require("./registry.js");

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function register(options) {
    const rival = makeRival(options);
    const before = registry.snapshot();
    registry.add(rival);
    journal.record(before, "REGISTER");
    return `OK REGISTER id=${rival.id} car=${rival.car} power=${rival.power} control=${rival.control}`;
  }

  function run(options) {
    const args = parseRun(options);
    const rival = registry.find(args.id);
    const before = registry.snapshot();
    const score = noteRun(rival, args.points, args.combo, args.clean);
    journal.record(before, "RUN");
    return `OK RUN id=${rival.id} score=${score} total=${rival.total} best=${rival.best} runs=${rival.runs}`;
  }

  function update(options) {
    const args = parseUpdate(options);
    const rival = registry.find(args.id);
    const before = registry.snapshot();
    rival[args.field] = args.value;
    journal.record(before, "UPDATE");
    return `OK UPDATE id=${args.id} field=${args.field} value=${args.value}`;
  }

  function remove(options) {
    requireExact(options, ["id"]);
    const rivalId = options.id;
    registry.find(rivalId);
    const before = registry.snapshot();
    registry.remove(rivalId);
    journal.record(before, "REMOVE");
    return `OK REMOVE id=${rivalId}`;
  }

  function rollback(options) {
    requireExact(options, ["n"]);
    const steps = parseIntStrict(options.n, 1, 100000);
    const target = journal.rewind(steps);
    if (target === undefined) throw new CommandError("EMPTY");
    registry.restore(target);
    return `OK ROLLBACK steps=${steps} rivals=${registry.size()}`;
  }

  return { registry, journal, register, run, update, remove, rollback };
}

module.exports = { createEngine };
