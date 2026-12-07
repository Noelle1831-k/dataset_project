"use strict";
const lexer = require("./lexer");
const { canonicalFields } = require("./domain");

function failure(code) {
  return { ok: false, lines: [], code };
}

function matches(doc, query, theme, status) {
  if (theme.length > 0 && doc.theme !== theme) return false;
  if (status.length > 0 && doc.status !== status) return false;
  if (query.length === 0) return true;
  const needle = lexer.decodeText(query).toLowerCase();
  const raw = query.toLowerCase();
  const title = doc.title.replace(/_/g, " ").toLowerCase();
  return doc.text.toLowerCase().includes(needle) || title.includes(needle)
    || doc.title.toLowerCase().includes(raw);
}

function sortValue(doc, metric) {
  if (metric === "score") return doc.score();
  if (metric === "chars") return doc.chars();
  if (metric === "words") return doc.words();
  return doc.revision;
}

function compareIds(left, right) {
  if (left.docId < right.docId) return -1;
  if (left.docId > right.docId) return 1;
  return 0;
}

function searchDocuments(docs, fields) {
  const allowed = new Set(["query", "theme", "status", "sort", "order", "limit"]);
  if (!lexer.cleanKeys(fields, allowed)) return failure("ARG");
  const query = fields.query === undefined ? "" : fields.query;
  const theme = fields.theme === undefined ? "" : fields.theme;
  const status = fields.status === undefined ? "" : fields.status;
  const sort = fields.sort === undefined ? "id" : fields.sort;
  const order = fields.order === undefined ? "asc" : fields.order;
  if (!lexer.textTokenOk(query)) return failure("RANGE");
  if (theme.length > 0 && !lexer.themeOk(theme)) return failure("DOMAIN");
  if (status.length > 0 && !lexer.statusOk(status)) return failure("DOMAIN");
  if (!["id", "chars", "words", "score", "revision"].includes(sort)) return failure("ARG");
  if (order !== "asc" && order !== "desc") return failure("ARG");
  const limit = lexer.parseInteger(fields.limit === undefined ? "10" : fields.limit, 1, 50);
  if (limit === null) return failure("ARG");
  const matched = docs.filter((doc) => matches(doc, query, theme, status));
  const direction = order === "desc" ? -1 : 1;
  const ranked = matched.slice();
  if (sort === "id") {
    ranked.sort((left, right) => direction * compareIds(left, right));
  } else {
    ranked.sort((left, right) => {
      const primary = direction * (sortValue(left, sort) - sortValue(right, sort));
      return primary !== 0 ? primary : compareIds(left, right);
    });
  }
  const shown = ranked.slice(0, limit);
  const lines = [`OK SEARCH count=${ranked.length} shown=${shown.length}`];
  for (const doc of shown) {
    lines.push(`DOC ${canonicalFields(doc)}`);
  }
  return { ok: true, lines, code: null };
}

function leaderboard(docs, fields) {
  const allowed = new Set(["metric", "theme", "limit"]);
  if (!lexer.cleanKeys(fields, allowed)) return failure("ARG");
  const metric = fields.metric === undefined ? "score" : fields.metric;
  const theme = fields.theme === undefined ? "" : fields.theme;
  if (!["score", "chars", "words", "revision"].includes(metric)) return failure("ARG");
  if (theme.length > 0 && !lexer.themeOk(theme)) return failure("DOMAIN");
  const limit = lexer.parseInteger(fields.limit === undefined ? "5" : fields.limit, 1, 20);
  if (limit === null) return failure("ARG");
  const eligible = docs.filter((doc) => theme.length === 0 || doc.theme === theme);
  const ordered = eligible.slice().sort((left, right) => {
    const primary = sortValue(right, metric) - sortValue(left, metric);
    return primary !== 0 ? primary : compareIds(left, right);
  });
  const lines = [`OK LEADERBOARD count=${ordered.length}`];
  for (let index = 0; index < Math.min(limit, ordered.length); index += 1) {
    const doc = ordered[index];
    lines.push(`RANK rank=${index + 1} id=${doc.docId} value=${sortValue(doc, metric)}`);
  }
  return { ok: true, lines, code: null };
}

module.exports = { searchDocuments, leaderboard };
