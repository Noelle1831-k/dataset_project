"use strict";

const { encodeSnapshot, documentScore } = require("./domain");

function createRegistry() {
  const byId = Object.create(null);
  let version = 0;

  function has(docId) {
    return byId[docId] !== undefined;
  }

  function find(docId) {
    return byId[docId];
  }

  function insert(doc) {
    byId[doc.docId] = doc;
  }

  function remove(docId) {
    delete byId[docId];
  }

  function size() {
    return Object.keys(byId).length;
  }

  function allDocs() {
    return Object.keys(byId).sort().map((docId) => byId[docId]);
  }

  function bump() {
    version += 1;
    return version;
  }

  function snapshot() {
    return encodeSnapshot(version, allDocs());
  }

  function restore(nextVersion, docs) {
    version = nextVersion;
    for (const docId of Object.keys(byId)) {
      delete byId[docId];
    }
    for (const docId of Object.keys(docs)) {
      byId[docId] = docs[docId];
    }
  }

  function totalWords() {
    return allDocs().reduce((sum, doc) => sum + doc.words, 0);
  }

  function totalScore() {
    return allDocs().reduce((sum, doc) => sum + documentScore(doc), 0);
  }

  return {
    has: has,
    find: find,
    insert: insert,
    remove: remove,
    size: size,
    allDocs: allDocs,
    bump: bump,
    snapshot: snapshot,
    restore: restore,
    totalWords: totalWords,
    totalScore: totalScore,
    version: () => version,
  };
}

module.exports = { createRegistry };
