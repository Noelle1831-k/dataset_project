"use strict";

const lexer = require("./lexer");

const ORDERS = ["id", "cases", "coverage", "cases_desc", "coverage_desc"];
const METRICS = ["coverage", "cases", "deficit"];

function compareId(left, right) {
  if (left.sid < right.sid) return -1;
  if (left.sid > right.sid) return 1;
  return 0;
}

function renderRow(row) {
  return "ROW " + row.sid + " kind=" + row.kind + " cases=" + row.cases + " coverage=" + row.coverage;
}

function filterRows(reg, fields) {
  lexer.requireSubset(fields, ["kind", "min_cov", "max_cases", "order", "limit"]);
  const kind = fields.kind;
  if (kind !== undefined && !lexer.KINDS.includes(kind)) throw new lexer.LexError("ARG");
  const minCov = fields.min_cov !== undefined ? lexer.parseInteger(fields.min_cov, 0, 10000) : 0;
  const maxCases = fields.max_cases !== undefined ? lexer.parseInteger(fields.max_cases, 0, 100000) : 100000;
  const order = fields.order !== undefined ? fields.order : "id";
  if (!ORDERS.includes(order)) throw new lexer.LexError("ARG");
  const limit = fields.limit !== undefined ? lexer.parseInteger(fields.limit, 1, 100) : 20;
  const rows = reg.allRows().filter((row) =>
    (kind === undefined || row.kind === kind) && row.coverage >= minCov && row.cases <= maxCases);
  rows.sort((left, right) => {
    let primary = 0;
    if (order === "cases") primary = left.cases - right.cases;
    if (order === "coverage") primary = left.coverage - right.coverage;
    if (order === "cases_desc") primary = right.cases - left.cases;
    if (order === "coverage_desc") primary = right.coverage - left.coverage;
    return primary === 0 ? compareId(left, right) : primary;
  });
  const selected = rows.slice(0, limit);
  const lines = ["FILTER " + selected.length];
  for (const row of selected) lines.push(renderRow(row));
  return lines;
}

function scoreFor(row, metric) {
  if (metric === "coverage") return row.coverage;
  if (metric === "cases") return row.cases;
  return Math.floor(((10000 - row.coverage) * row.cases) / 1000);
}

function rankRows(reg, fields) {
  lexer.requireSubset(fields, ["metric", "limit"]);
  const metric = fields.metric !== undefined ? fields.metric : "coverage";
  if (!METRICS.includes(metric)) throw new lexer.LexError("ARG");
  const limit = fields.limit !== undefined ? lexer.parseInteger(fields.limit, 1, 100) : 5;
  const scored = reg.allRows().map((row) => ({ score: scoreFor(row, metric), sid: row.sid }));
  scored.sort((left, right) => (left.score !== right.score ? right.score - left.score
    : (left.sid < right.sid ? -1 : left.sid > right.sid ? 1 : 0)));
  const selected = scored.slice(0, limit);
  const lines = ["RANK " + selected.length];
  for (let index = 0; index < selected.length; index += 1) {
    lines.push("ROW " + (index + 1) + " id=" + selected[index].sid + " score=" + selected[index].score);
  }
  return lines;
}

module.exports = { ORDERS, METRICS, compareId, filterRows, scoreFor, rankRows };
