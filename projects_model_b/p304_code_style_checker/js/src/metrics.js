"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

function evaluateMetrics(records) {
  const scores = records.filter((record) => record.audits > 0).map((record) => record.score).sort((a, b) => a - b);
  const counts = {};
  for (const status of domain.STATUSES) counts[status] = 0;
  for (const record of records) counts[record.status] += 1;
  let average = 0;
  let median = 0;
  let minimum = 0;
  let maximum = 0;
  if (scores.length > 0) {
    const total = scores.reduce((sum, value) => sum + value, 0);
    average = Math.floor(total / scores.length);
    const middle = Math.floor(scores.length / 2);
    median = scores.length % 2 === 1 ? scores[middle] : Math.floor((scores[middle - 1] + scores[middle]) / 2);
    minimum = scores[0];
    maximum = scores[scores.length - 1];
  }
  return {
    files: records.length,
    audited: scores.length,
    clean: counts.CLEAN,
    review: counts.REVIEW,
    block: counts.BLOCK,
    pending: counts.PENDING,
    avg: average,
    median,
    min: minimum,
    max: maximum,
  };
}

function handleReport(registry, tokens) {
  if (tokens.length > 2) return ["ERR ARG_COUNT"];
  if (tokens.length === 1) {
    const stats = evaluateMetrics(registry.records());
    const fields = Object.entries(stats).map(([key, value]) => `${key}=${value}`).join(" ");
    return [`OK REPORT ${fields}`];
  }
  const idResult = lexer.decodeId(tokens[1]);
  if (idResult.error) return ["ERR " + idResult.error];
  const record = registry.get(idResult.value);
  if (record === undefined) return ["ERR NOT_FOUND"];
  return [
    `FILE id=${record.file_id} path=${record.path} lang=${record.lang} lines=${record.lines} score=${record.score} grade=${record.grade} status=${record.status} audits=${record.audits}`,
    `VARS indent=${record.indent} naming=${record.naming} unused=${record.unused} docs=${record.docs}`,
  ];
}

module.exports = { evaluateMetrics, handleReport };
