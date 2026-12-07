"use strict";

const { SEVERITIES, WEIGHTS } = require("./domain");
const { LANGS, RULE_RE, onlyKeys, optional, parseInteger } = require("./lexer");
const { getFile } = require("./registry");

function prepare(registry, args) {
  onlyKeys(args, ["file", "lang", "severity", "rule", "minline", "maxline", "sort", "limit"]);
  const fileId = optional(args, "file");
  if (fileId !== undefined) getFile(registry, fileId);
  const lang = optional(args, "lang");
  if (lang !== undefined && !LANGS.includes(lang)) throw new Error("ARG");
  const severity = optional(args, "severity");
  if (severity !== undefined && !SEVERITIES.includes(severity)) throw new Error("ARG");
  const rule = optional(args, "rule");
  if (rule !== undefined && !RULE_RE.test(rule)) throw new Error("ARG");
  const low = parseInteger(optional(args, "minline", "0"), 0, 1000000);
  const high = parseInteger(optional(args, "maxline", "1000000"), 0, 1000000);
  if (low > high) throw new Error("RANGE");
  const sort = optional(args, "sort", "id");
  if (!["id", "risk", "line"].includes(sort)) throw new Error("ARG");
  const limit = parseInteger(optional(args, "limit", "500"), 1, 500);
  return { fileId, lang, severity, rule, low, high, sort, limit };
}

function compareText(a, b) {
  if (a < b) return -1;
  if (a > b) return 1;
  return 0;
}

function filterIssues(registry, args) {
  const view = prepare(registry, args);
  const found = [];
  for (const record of registry.issues.values()) {
    const source = registry.files.get(record.fileId);
    if (view.fileId !== undefined && record.fileId !== view.fileId) continue;
    if (view.lang !== undefined && source.lang !== view.lang) continue;
    if (view.severity !== undefined && record.severity !== view.severity) continue;
    if (view.rule !== undefined && record.rule !== view.rule) continue;
    if (record.line < view.low || record.line > view.high) continue;
    found.push(record);
  }
  if (view.sort === "risk") {
    found.sort((a, b) => (WEIGHTS[b.severity] - WEIGHTS[a.severity]) || compareText(a.id, b.id));
  } else if (view.sort === "line") {
    found.sort((a, b) => (a.line - b.line) || compareText(a.fileId, b.fileId) || compareText(a.id, b.id));
  } else {
    found.sort((a, b) => compareText(a.id, b.id));
  }
  return found.slice(0, view.limit);
}

function rankFiles(registry, top) {
  const rows = [];
  for (const source of registry.files.values()) {
    let open = 0;
    let risk = 0;
    for (const record of registry.issues.values()) {
      if (record.fileId === source.id) { open += 1; risk += WEIGHTS[record.severity]; }
    }
    if (open > 0) rows.push({ fileId: source.id, open, risk });
  }
  rows.sort((a, b) => (b.risk - a.risk) || (b.open - a.open) || compareText(a.fileId, b.fileId));
  return rows.slice(0, top);
}

module.exports = { prepare, filterIssues, rankFiles };
