"use strict";

const JOURNAL_CAP = 64;

function createJournal(cap) {
  const limit = cap === undefined ? JOURNAL_CAP : cap;
  const entries = [];
  let totalCommits = 0;

  function push(entry) {
    entries.push(entry);
    totalCommits += 1;
    if (entries.length > limit) entries.shift();
  }

  function recordRegister(article) {
    push({ kind: "reg", hid: article.hid });
  }

  function recordUpdate(article, before) {
    push({ kind: "upd", hid: article.hid, before });
  }

  function recordRemove(article) {
    push({ kind: "rem", hid: article.hid, snap: { ...article } });
  }

  function depth() {
    return entries.length;
  }

  function isEmpty() {
    return entries.length === 0;
  }

  function peek() {
    if (entries.length === 0) return null;
    return entries[entries.length - 1];
  }

  function pop() {
    if (entries.length === 0) return null;
    return entries.pop();
  }

  function clear() {
    entries.length = 0;
  }

  function replayHint(n) {
    if (n < 1 || n > limit) return "BAD_ARG";
    if (n > entries.length) return "EMPTY_JOURNAL";
    return null;
  }

  return {
    recordRegister, recordUpdate, recordRemove, depth, isEmpty, peek, pop, clear, replayHint,
    cap: () => limit,
    commits: () => totalCommits
  };
}

module.exports = { JOURNAL_CAP, createJournal };
