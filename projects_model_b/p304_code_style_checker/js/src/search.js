"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

const FILTER_KEYS = new Set(["id", "path", "lang", "grade", "status", "min_score", "max_score", "sort", "order", "limit"]);
const SORT_KEYS = new Set(["id", "path", "lang", "score", "lines", "grade"]);
const GRADES = new Set(["A", "B", "C", "D", "F", "-"]);
const ORDERS = new Set(["ASC", "DESC"]);
const FIELD_NAMES = { id: "file_id", path: "path", lang: "lang", score: "score", lines: "lines", grade: "grade" };

function parseFilter(input) {
  const parsed = lexer.parsePairs(input);
  if (parsed.error) return { spec: null, error: parsed.error };
  for (const key of Object.keys(parsed.pairs)) {
    if (!FILTER_KEYS.has(key)) return { spec: null, error: "BAD_KEY" };
  }
  const spec = { sort: "id", order: "ASC", limit: 1000 };
  for (const [key, raw] of Object.entries(parsed.pairs)) {
    if (["id", "path", "lang"].includes(key)) {
      const result = key === "id" ? lexer.decodeId(raw) : key === "path" ? lexer.decodePath(raw) : lexer.decodeLang(raw);
      if (result.error) return { spec: null, error: result.error };
      spec[key] = result.value;
    } else if (["grade", "status", "sort", "order"].includes(key)) {
      const value = key === "sort" ? raw.toLowerCase() : raw.toUpperCase();
      const allowed = { grade: GRADES, status: new Set(domain.STATUSES), sort: SORT_KEYS, order: ORDERS }[key];
      if (!allowed.has(value)) return { spec: null, error: "BAD_KEY" };
      spec[key] = value;
    } else if (key === "limit") {
      const result = lexer.decodeInt(raw, 1, 1000);
      if (result.error) return { spec: null, error: result.error };
      spec[key] = result.value;
    } else {
      const result = lexer.decodeInt(raw, key === "min_score" ? -1 : 0, 10000);
      if (result.error) return { spec: null, error: result.error };
      spec[key] = result.value;
    }
  }
  if (spec.min_score !== undefined && spec.min_score > (spec.max_score ?? 10000)) {
    return { spec: null, error: "BAD_RANGE" };
  }
  return { spec, error: null };
}

function compareRows(spec) {
  return (left, right) => {
    const leftValue = left[FIELD_NAMES[spec.sort]];
    const rightValue = right[FIELD_NAMES[spec.sort]];
    let primary = leftValue < rightValue ? -1 : leftValue > rightValue ? 1 : 0;
    if (spec.order === "DESC") primary = -primary;
    if (primary !== 0) return primary;
    if (left.path !== right.path) return left.path < right.path ? -1 : 1;
    return left.file_id < right.file_id ? -1 : left.file_id > right.file_id ? 1 : 0;
  };
}

function handleFilter(registry, tokens) {
  const parsed = parseFilter(tokens.slice(1));
  if (parsed.error) return ["ERR " + parsed.error];
  const spec = parsed.spec;
  const rows = registry.records().filter((record) => {
    if (spec.id !== undefined && record.file_id !== spec.id) return false;
    if (spec.path !== undefined && record.path !== spec.path) return false;
    if (spec.lang !== undefined && record.lang !== spec.lang) return false;
    if (spec.grade !== undefined && record.grade !== spec.grade) return false;
    if (spec.status !== undefined && record.status !== spec.status) return false;
    if (record.score < (spec.min_score ?? -1) || record.score > (spec.max_score ?? 10000)) return false;
    return true;
  });
  rows.sort(compareRows(spec));
  const visible = rows.slice(0, spec.limit);
  const lines = [`OK FILTER count=${visible.length}`];
  for (const record of visible) {
    lines.push(`ROW id=${record.file_id} path=${record.path} lang=${record.lang} lines=${record.lines} score=${record.score} grade=${record.grade} status=${record.status} audits=${record.audits}`);
  }
  return lines;
}

function handleLeaderboard(registry, tokens) {
  let limit = 5;
  let lang;
  let seenLimit = false;
  for (const token of tokens.slice(1)) {
    if (token.includes("=")) {
      const parsed = lexer.parsePairs([token]);
      if (parsed.error || !Object.hasOwn(parsed.pairs, "lang")) return ["ERR BAD_KEY"];
      if (lang !== undefined) return ["ERR SYNTAX"];
      const result = lexer.decodeLang(parsed.pairs.lang);
      if (result.error) return ["ERR " + result.error];
      lang = result.value;
    } else {
      if (seenLimit) return ["ERR SYNTAX"];
      const result = lexer.decodeInt(token, 1, 50);
      if (result.error) return ["ERR " + result.error];
      limit = result.value;
      seenLimit = true;
    }
  }
  const rows = registry.audited().filter((record) => lang === undefined || record.lang === lang);
  rows.sort((left, right) => {
    if (left.score !== right.score) return right.score - left.score;
    if (left.path !== right.path) return left.path < right.path ? -1 : 1;
    return left.file_id < right.file_id ? -1 : left.file_id > right.file_id ? 1 : 0;
  });
  const visible = rows.slice(0, limit);
  const lines = [`OK LEADERBOARD count=${visible.length}`];
  visible.forEach((record, index) => {
    lines.push(`RANK pos=${index + 1} id=${record.file_id} score=${record.score} path=${record.path} grade=${record.grade}`);
  });
  return lines;
}

module.exports = { parseFilter, handleFilter, handleLeaderboard };
