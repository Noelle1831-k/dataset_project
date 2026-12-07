"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

function createSearch(registry) {
  const sortKeys = ["id", "kind", "src", "dst", "size", "priority", "status", "score"];

  function parse(args) {
    const criterion = {};
    for (const token of args) {
      const pair = lexer.splitAssignment(token);
      if (pair === null) return { code: "BAD_SYNTAX" };
      let decoded;
      if (["kind", "src", "dst", "status"].includes(pair.key)) {
        if (pair.key === "kind") decoded = lexer.decodeWord(pair.value, domain.KINDS);
        else if (pair.key === "status") decoded = lexer.decodeWord(pair.value, domain.STATUSES);
        else decoded = lexer.decodeWord(pair.value, domain.FORMATS);
      } else if (pair.key === "min_size" || pair.key === "max_size") {
        decoded = lexer.decodeInt(pair.value, 0, 1000000);
      } else if (pair.key === "min_score") {
        decoded = lexer.decodeInt(pair.value, 0, 1000);
      } else if (pair.key === "sort") {
        const value = pair.value.toLowerCase();
        decoded = sortKeys.includes(value) ? value : null;
      } else if (pair.key === "order") {
        const value = pair.value.toLowerCase();
        decoded = ["asc", "desc"].includes(value) ? value : null;
      } else if (pair.key === "top") {
        decoded = lexer.decodeInt(pair.value, 0, 100);
      } else {
        return { code: "BAD_FIELD" };
      }
      if (decoded === null) return { code: "BAD_VALUE" };
      criterion[pair.key] = decoded;
    }
    return { code: "", criterion };
  }

  function matches(record, criterion) {
    if (criterion.kind !== undefined && record.kind !== criterion.kind) return false;
    if (criterion.src !== undefined && record.src !== criterion.src) return false;
    if (criterion.dst !== undefined && record.dst !== criterion.dst) return false;
    if (criterion.status !== undefined && record.status !== criterion.status) return false;
    if (criterion.min_size !== undefined && record.size < criterion.min_size) return false;
    if (criterion.max_size !== undefined && record.size > criterion.max_size) return false;
    if (criterion.min_score !== undefined && record.score < criterion.min_score) return false;
    return true;
  }

  function run(args) {
    const parsed = parse(args);
    if (parsed.code) return { code: parsed.code };
    const chosen = registry.allRecords().filter((record) => matches(record, parsed.criterion));
    const key = parsed.criterion.sort || "id";
    const descending = (parsed.criterion.order || "asc") === "desc";
    chosen.sort((left, right) => {
      if (left.id < right.id) return -1;
      if (left.id > right.id) return 1;
      return 0;
    });
    chosen.sort((left, right) => {
      if (left[key] < right[key]) return descending ? 1 : -1;
      if (left[key] > right[key]) return descending ? -1 : 1;
      return 0;
    });
    const limit = parsed.criterion.top === undefined ? 100 : parsed.criterion.top;
    const selected = chosen.slice(0, limit);
    return { code: "", records: selected, count: selected.length };
  }

  return { parse, run };
}

module.exports = { createSearch };
