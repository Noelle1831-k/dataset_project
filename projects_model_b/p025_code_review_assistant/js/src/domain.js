"use strict";

const { LANGS, RULE_RE, parseInteger, validateId } = require("./lexer");
const SEVERITIES = ["LOW", "MEDIUM", "HIGH", "CRITICAL"];
const WEIGHTS = { LOW: 10, MEDIUM: 25, HIGH: 50, CRITICAL: 90 };
const SEVERITY_RANK = { LOW: 1, MEDIUM: 2, HIGH: 3, CRITICAL: 4 };

function weightOf(severity) { return WEIGHTS[severity]; }

function buildFile(fileId, lang, locText) {
  const id = validateId(fileId);
  if (!LANGS.includes(lang)) throw new Error("ARG");
  return { id, lang, loc: parseInteger(locText, 1, 1000000) };
}

function buildIssue(issueId, fileId, rule, severity, lineText, fileLoc) {
  const id = validateId(issueId);
  validateId(fileId);
  if (typeof rule !== "string" || !RULE_RE.test(rule)) throw new Error("ARG");
  if (!SEVERITIES.includes(severity)) throw new Error("ARG");
  const line = parseInteger(lineText, 1, 1000000);
  if (line > fileLoc) throw new Error("RANGE");
  return { id, fileId, rule, severity, line };
}

function changeSeverity(value) {
  if (!SEVERITIES.includes(value)) throw new Error("ARG");
  return value;
}

function changeLine(value, fileLoc) { return parseInteger(value, 1, fileLoc); }

module.exports = { SEVERITIES, WEIGHTS, SEVERITY_RANK, weightOf, buildFile, buildIssue, changeSeverity, changeLine };
