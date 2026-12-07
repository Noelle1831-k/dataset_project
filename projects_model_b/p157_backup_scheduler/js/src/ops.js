"use strict";

// Stateful operations, policy rules and failure threshold triggers.
const { LexError, parseIdentifier, parseInteger } = require("./lexer");
const { bumpFailure, checkFrequency, makeJob, settleSuccess } = require("./domain");

function createEngine(registry, journal) {
  function requireJob(id) {
    if (!registry.has(id)) throw new LexError("NOT_FOUND");
    return registry.get(id);
  }

  function commit(op, mutate) {
    journal.record(op, registry.snapshot());
    return mutate();
  }

  return {
    register(pairs) {
      if (registry.has(pairs.id)) throw new LexError("DUP_ID");
      const job = makeJob(
        parseIdentifier(pairs.id),
        pairs.src,
        pairs.dest,
        pairs.freq,
        parseInteger(pairs.size, 0, 1000000, "BAD_SIZE"),
        parseInteger(pairs.priority, 0, 100, "BAD_PRIORITY")
      );
      commit("REGISTER", () => registry.add(job));
      return ["OK REGISTERED id=" + job.id + " total=" + registry.size()];
    },
    update(pairs) {
      const job = requireJob(pairs.id);
      const field = pairs.field;
      let value;
      if (field === "priority") value = parseInteger(pairs.value, 0, 100, "BAD_PRIORITY");
      else if (field === "size") value = parseInteger(pairs.value, 0, 1000000, "BAD_SIZE");
      else if (field === "freq") value = checkFrequency(pairs.value);
      else if (field === "dest") value = pairs.value;
      else throw new LexError("BAD_FIELD");
      commit("UPDATE", () => {
        job[field] = value;
      });
      return ["OK UPDATED id=" + job.id + " field=" + field + " value=" + value];
    },
    remove(pairs) {
      const job = requireJob(pairs.id);
      commit("REMOVE", () => registry.remove(job.id));
      return ["OK REMOVED id=" + job.id + " total=" + registry.size()];
    },
    run(pairs) {
      const job = requireJob(pairs.id);
      const result = pairs.result;
      if (result !== "ok" && result !== "fail") throw new LexError("BAD_RESULT");
      const amount = parseInteger(pairs.bytes, 0, 1000000000, "BAD_BYTES");
      commit("RUN", () => {
        job.runs += 1;
        job.last = result;
        if (result === "ok") {
          job.bytes += amount;
          settleSuccess(job);
        } else {
          bumpFailure(job);
        }
      });
      return [
        "OK RAN id=" + job.id + " result=" + result + " status=" + job.status +
          " runs=" + job.runs + " failures=" + job.failures + " bytes=" + job.bytes,
      ];
    },
    rollback(pairs) {
      const steps = parseInteger(pairs.steps, 1, 100, "BAD_STEPS");
      if (journal.depth() === 0) throw new LexError("NO_HISTORY");
      if (steps > journal.depth()) throw new LexError("BAD_STEPS");
      const rows = journal.replay(steps);
      registry.restore(rows);
      return ["OK ROLLBACK steps=" + steps + " restored=" + registry.size()];
    },
  };
}

module.exports = { createEngine };
