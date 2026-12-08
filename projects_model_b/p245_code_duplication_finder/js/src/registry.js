"use strict";

const { MAX_FILES, MAX_TOKEN_POOL, makeSourceFile } = require("./domain");

function createRegistry() {
  const files = new Map();
  const pool = new Map();
  const words = [];

  function intern(word) {
    if (pool.has(word)) return pool.get(word);
    if (words.length >= MAX_TOKEN_POOL) return -1;
    const ident = words.length;
    pool.set(word, ident);
    words.push(word);
    return ident;
  }

  function wordAt(ident) {
    if (ident < 0 || ident >= words.length) return "?";
    return words[ident];
  }

  function size() {
    return files.size;
  }

  function has(name) {
    return files.has(name);
  }

  function get(name) {
    return files.get(name);
  }

  function names() {
    return Array.from(files.keys()).sort((a, b) => (a < b ? -1 : a > b ? 1 : 0));
  }

  function filesInOrder() {
    return names().map((name) => ({ name, ids: files.get(name).tokenIds }));
  }

  function add(entry) {
    if (files.size >= MAX_FILES || files.has(entry.name)) return false;
    files.set(entry.name, entry);
    return true;
  }

  function drop(name) {
    return files.delete(name);
  }

  function setTokens(name, tokenIds) {
    const entry = files.get(name);
    if (!entry) return false;
    entry.tokenIds = tokenIds.slice();
    return true;
  }

  function restore(entry) {
    files.set(entry.name, makeSourceFile(entry.name, entry.tokenIds));
    return true;
  }

  function totalTokens() {
    let total = 0;
    for (const entry of files.values()) total += entry.tokenIds.length;
    return total;
  }

  return {
    intern, wordAt, size, has, get, names, filesInOrder, add, drop, setTokens,
    restore, totalTokens,
  };
}

module.exports = { createRegistry };
