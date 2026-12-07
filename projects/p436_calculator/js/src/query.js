'use strict';

const { isName, parseInteger } = require('./parser');

function classify(tok) {
  const parsed = parseInteger(tok);
  if (parsed.ok) {
    return 'NUM';
  }
  if (isName(tok)) {
    return 'NAME';
  }
  return 'OTHER';
}

function resolveOperand(store, tok) {
  const kind = classify(tok);
  if (kind === 'NUM') {
    return { status: 'OK', value: parseInteger(tok).value };
  }
  if (kind === 'NAME') {
    if (!store.has(tok)) {
      return { status: 'NOENT', value: 0 };
    }
    return { status: 'OK', value: store.get(tok) };
  }
  return { status: 'BADARG', value: 0 };
}

function historyWindow(hist, limit) {
  const entries = hist.tail(limit);
  return entries.length === 0 ? [] : entries;
}

function entryLine(entry) {
  return '#' + String(entry.seq) + ' ' + entry.text;
}

function describe(entries) {
  const lines = [];
  entries.forEach((entry) => {
    if (entry.text.length === 0) {
      return;
    }
    lines.push(entryLine(entry));
  });
  return lines;
}

module.exports = { classify, resolveOperand, historyWindow, entryLine, describe };
