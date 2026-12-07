"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

function createEngine(registry) {
  function register(args) {
    if (args.length !== 5 && args.length !== 6) return { code: "BAD_SYNTAX" };
    const id = lexer.decodeId(args[0]);
    if (id === null) return { code: "BAD_ID" };
    const kind = lexer.decodeWord(args[1], domain.KINDS);
    if (kind === null) return { code: "BAD_KIND" };
    const src = lexer.decodeWord(args[2], domain.KINDS[kind]);
    const dst = lexer.decodeWord(args[3], domain.KINDS[kind]);
    if (src === null || dst === null) return { code: "BAD_FORMAT" };
    const size = lexer.decodeInt(args[4], 1, 1000000);
    const priority = args.length === 6 ? lexer.decodeInt(args[5], 0, 5) : 0;
    if (size === null || priority === null) return { code: "BAD_VALUE" };
    if (registry.get(id) !== undefined) return { code: "DUPLICATE" };
    registry.add(domain.buildRecord(id, kind, src, dst, size, priority));
    return { code: "", data: { id } };
  }

  function update(args) {
    if (args.length < 2) return { code: "BAD_SYNTAX" };
    const id = lexer.decodeId(args[0]);
    if (id === null) return { code: "BAD_ID" };
    const current = registry.get(id);
    if (current === undefined) return { code: "NOT_FOUND" };
    const pending = {};
    for (let index = 1; index < args.length; index += 1) {
      const pair = lexer.splitAssignment(args[index]);
      if (pair === null || !["priority", "size", "dst", "status"].includes(pair.key)) {
        return { code: "BAD_FIELD" };
      }
      let decoded;
      if (pair.key === "priority") decoded = lexer.decodeInt(pair.value, 0, 5);
      else if (pair.key === "size") decoded = lexer.decodeInt(pair.value, 1, 1000000);
      else if (pair.key === "dst") decoded = lexer.decodeWord(pair.value, domain.KINDS[current.kind]);
      else decoded = lexer.decodeWord(pair.value, domain.STATUSES);
      if (decoded === null) return { code: "BAD_VALUE" };
      pending[pair.key] = decoded;
    }
    Object.assign(current, pending);
    return { code: "", data: { id, changes: Object.keys(pending).length } };
  }

  function remove(args) {
    if (args.length !== 1) return { code: "BAD_SYNTAX" };
    const id = lexer.decodeId(args[0]);
    if (id === null) return { code: "BAD_ID" };
    if (registry.remove(id) === undefined) return { code: "NOT_FOUND" };
    return { code: "", data: { id } };
  }

  function convert(args) {
    if (args.length !== 1 && args.length !== 2) return { code: "BAD_SYNTAX" };
    const id = lexer.decodeId(args[0]);
    if (id === null) return { code: "BAD_ID" };
    const profile = args.length === 1 ? "balanced" : lexer.decodeWord(args[1], domain.PROFILES);
    if (profile === null) return { code: "BAD_VALUE" };
    const record = registry.get(id);
    if (record === undefined) return { code: "NOT_FOUND" };
    record.score = domain.computeScore(record.kind, record.size, profile);
    record.attempts += 1;
    record.status = "converted";
    return { code: "", data: { id, score: record.score } };
  }

  return { register, update, remove, convert };
}

module.exports = { createEngine };
