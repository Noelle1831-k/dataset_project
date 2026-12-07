"use strict";
const THEMES = Object.freeze(["light", "dark", "solar", "mono"]);
const STATUSES = Object.freeze(["active", "archived"]);

function wordCount(text) {
  const pieces = text.split(/\s+/);
  let total = 0;
  for (const piece of pieces) {
    if (piece.length > 0) {
      total += 1;
    }
  }
  return total;
}

function lineCount(text) {
  if (text.length === 0) {
    return 0;
  }
  let lines = 1;
  for (const ch of text) {
    if (ch === "\n") {
      lines += 1;
    }
  }
  return lines;
}

function createDocument(docId, title, theme, status, text) {
  return {
    docId, title, theme, status, text, revision: 0,
    chars() { return this.text.length; },
    words() { return wordCount(this.text); },
    lines() { return lineCount(this.text); },
    score() { return this.chars() + 4 * this.words() + 2 * this.revision; },
  };
}

function documentScore(doc) {
  return doc.score();
}

function canonicalFields(doc) {
  return `id=${doc.docId} title=${doc.title} theme=${doc.theme} status=${doc.status} ` +
    `rev=${doc.revision} chars=${doc.chars()} words=${doc.words()} score=${doc.score()}`;
}

module.exports = {
  THEMES, STATUSES, wordCount, lineCount, createDocument, documentScore,
  canonicalFields,
};
