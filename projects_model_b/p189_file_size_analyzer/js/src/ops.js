"use strict";

const { buildRecord, domainError } = require("./domain");
const { renderFilter, renderLeaderboard, reportLine } = require("./metrics");
const { filterRecords, leaderboard } = require("./search");

function createEngine(registry, journal) {
  function execute(request) {
    const cmd = request.cmd;
    const args = request.args;
    if (cmd === "REGISTER") {
      const record = buildRecord(args[0], args[1], args[2], args[3]);
      if (registry.has(record.id)) throw domainError("EXISTS");
      registry.add(record);
      journal.push("REGISTER", record.id, null);
      return ["OK REGISTER id=" + record.id];
    }
    if (cmd === "UPDATE") {
      const old = registry.get(args[0]);
      const record = buildRecord(old.id, old.path, args[1], args[2]);
      registry.put(record);
      journal.push("UPDATE", record.id, old);
      return ["OK UPDATE id=" + record.id];
    }
    if (cmd === "REMOVE") {
      const old = registry.get(args[0]);
      registry.discard(old.id);
      journal.push("REMOVE", old.id, old);
      return ["OK REMOVE id=" + old.id];
    }
    if (cmd === "FILTER") {
      return renderFilter(filterRecords(registry.records(), args[0],
        args[1], args[2]));
    }
    if (cmd === "LEADERBOARD") {
      return renderLeaderboard(leaderboard(registry.records(), args[0]));
    }
    if (cmd === "REPORT") return [reportLine(registry.records())];
    if (cmd === "ROLLBACK") {
      const actual = journal.rollback(registry, args[0]);
      return ["ROLLBACK count=" + actual];
    }
    throw domainError("SYNTAX");
  }
  return { execute };
}

module.exports = { createEngine };
