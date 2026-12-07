"use strict";
const lexer = require("./lexer");

function medianLower(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function percentileP90(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const index = Math.floor((9 * ordered.length + 9) / 10) - 1;
  return ordered[index];
}

function globalReport(registry) {
  const docs = registry.ordered();
  let chars = 0;
  let words = 0;
  for (const doc of docs) {
    chars += doc.chars();
    words += doc.words();
  }
  const values = docs.map((doc) => doc.chars());
  const mean = docs.length === 0 ? 0 : Math.floor(chars / docs.length);
  let top = "-";
  if (docs.length > 0) {
    const ranked = docs.slice().sort((left, right) => {
      const byScore = right.score() - left.score();
      if (byScore !== 0) return byScore;
      if (left.docId < right.docId) return -1;
      if (left.docId > right.docId) return 1;
      return 0;
    });
    top = ranked[0].docId;
  }
  const lines = [
    `OK REPORT docs=${docs.length} active=${registry.activeCount()} ` +
    `archived=${registry.archivedCount()} chars=${chars} words=${words} mean=${mean} ` +
    `median=${medianLower(values)} p90=${percentileP90(values)} top=${top}`,
  ];
  return lines;
}

function documentReport(doc, journal) {
  return [
    `OK REPORT id=${doc.docId} chars=${doc.chars()} words=${doc.words()} ` +
    `lines=${doc.lines()} score=${doc.score()} rev=${doc.revision} ` +
    `history=${journal.history(doc.docId)}`,
  ];
}

function report(registry, journal, fields) {
  if (!lexer.cleanKeys(fields, new Set(["id"]))) {
    return { ok: false, lines: [], code: "ARG" };
  }
  if (Object.prototype.hasOwnProperty.call(fields, "id")) {
    const doc = registry.get(fields.id);
    if (doc === undefined) {
      return { ok: false, lines: [], code: "NOT_FOUND" };
    }
    return { ok: true, lines: documentReport(doc, journal), code: null };
  }
  return { ok: true, lines: globalReport(registry), code: null };
}

module.exports = { medianLower, percentileP90, globalReport, documentReport, report };
