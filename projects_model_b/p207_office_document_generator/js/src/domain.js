"use strict";

const KINDS = ["LETTER", "MEMO", "REPORT", "SLIDES"];
const STYLES = ["BASIC", "PRO", "POLISHED"];
const STYLE_BONUS = { BASIC: 0, PRO: 250, POLISHED: 500 };
const ALERT_SCORE = 2000;

function createDocument(docId, kind, style, words, tables, images, version) {
  return {
    docId: docId,
    kind: kind,
    style: style,
    words: words,
    tables: tables,
    images: images,
    created: version,
    updated: version,
  };
}

function documentScore(doc) {
  return doc.words * 3 + doc.tables * 150 + doc.images * 120 + STYLE_BONUS[doc.style];
}

function needsAlert(doc) {
  return documentScore(doc) >= ALERT_SCORE;
}

function touchDocument(doc, version) {
  return {
    docId: doc.docId,
    kind: doc.kind,
    style: doc.style,
    words: doc.words,
    tables: doc.tables,
    images: doc.images,
    created: doc.created,
    updated: version,
  };
}

function encodeSnapshot(version, docs) {
  const ordered = docs.slice().sort((left, right) => (left.docId < right.docId ? -1 : 1));
  const parts = ["v" + version];
  for (const doc of ordered) {
    parts.push([
      doc.docId, doc.kind, doc.style, doc.words, doc.tables, doc.images,
      doc.created, doc.updated,
    ].join("|"));
  }
  return parts.join(";");
}

function decodeSnapshot(text) {
  const chunks = text.split(";");
  const version = Number(chunks[0].slice(1));
  const docs = Object.create(null);
  for (const chunk of chunks.slice(1)) {
    const fields = chunk.split("|");
    const doc = createDocument(
      fields[0], fields[1], fields[2], Number(fields[3]),
      Number(fields[4]), Number(fields[5]), Number(fields[6]),
    );
    doc.updated = Number(fields[7]);
    docs[doc.docId] = doc;
  }
  return { version: version, docs: docs };
}

module.exports = {
  KINDS,
  STYLES,
  STYLE_BONUS,
  ALERT_SCORE,
  createDocument,
  documentScore,
  needsAlert,
  touchDocument,
  encodeSnapshot,
  decodeSnapshot,
};
