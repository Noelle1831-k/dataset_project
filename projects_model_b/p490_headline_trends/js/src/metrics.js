"use strict";

const lexer = require("./lexer");
const domain = require("./domain");
const { sortArticles } = require("./search");

const REPORT_KEYS = ["cat"];
const INSPECT_KEYS = ["id"];

function medianOf(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const n = ordered.length;
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) return ordered[mid];
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function percentileOf(values, pct) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const idx = Math.floor(((ordered.length - 1) * pct) / 100);
  return ordered[idx];
}

function outlierCount(values, mean) {
  if (mean <= 0) return 0;
  const limit = 2 * mean;
  let total = 0;
  for (const value of values) {
    if (value > limit) total += 1;
  }
  return total;
}

function evaluateMetrics(registry) {
  function cohort(cat) {
    return registry.byCategory(cat);
  }

  function report(fields) {
    for (const key of Object.keys(fields)) {
      if (REPORT_KEYS.indexOf(key) < 0) return { ok: false, lines: ["ERR " + lexer.ERR_BAD_ARG] };
    }
    let cat = null;
    if (Object.prototype.hasOwnProperty.call(fields, "cat")) {
      const decoded = lexer.decodeCategory(fields.cat);
      if (decoded.error) return { ok: false, lines: ["ERR " + decoded.error] };
      cat = decoded.value;
    }
    const pool = cohort(cat);
    if (pool.length === 0) return { ok: true, lines: ["REPORT 0 0 0 0 0"] };
    const heats = pool.map((article) => domain.computeHeat(article));
    let total = 0;
    for (const value of heats) total += value;
    const mean = Math.floor(total / heats.length);
    const median = medianOf(heats);
    const p90 = percentileOf(heats, 90);
    const outliers = outlierCount(heats, mean);
    return {
      ok: true,
      lines: ["REPORT " + [pool.length, mean, median, p90, outliers].map(String).join(" ")]
    };
  }

  function inspect(fields) {
    for (const key of Object.keys(fields)) {
      if (INSPECT_KEYS.indexOf(key) < 0) return { ok: false, lines: ["ERR " + lexer.ERR_BAD_ARG] };
    }
    if (!Object.prototype.hasOwnProperty.call(fields, "id")) {
      return { ok: false, lines: ["ERR " + lexer.ERR_SYNTAX] };
    }
    const article = registry.get(fields.id);
    if (article === null) return { ok: false, lines: ["ERR NOT_FOUND"] };
    const pool = registry.all();
    let total = 0;
    for (const item of pool) total += domain.computeHeat(item);
    const mean = pool.length > 0 ? Math.floor(total / pool.length) : 0;
    const ranked = sortArticles(pool, "heat");
    let rank = 0;
    for (let i = 0; i < ranked.length; i += 1) {
      if (ranked[i].hid === article.hid) {
        rank = i + 1;
        break;
      }
    }
    const delta = domain.computeHeat(article) - mean;
    return {
      ok: true,
      lines: ["INSIGHT " + [article.hid, article.cat, String(article.sent), String(article.reads),
        String(article.shares), String(domain.computeHeat(article)), String(rank),
        String(delta)].join(" ")]
    };
  }

  return { cohort, report, inspect };
}

module.exports = { evaluateMetrics, medianOf, percentileOf, outlierCount };
