"use strict";

const { tagList } = require("./domain");

function createRegistry() {
  const items = new Map();
  const langCounts = new Map();
  const tagCounts = new Map();

  function offer(snippet) {
    langCounts.set(snippet.lang, (langCounts.get(snippet.lang) || 0) + 1);
    for (const tag of tagList(snippet)) {
      tagCounts.set(tag, (tagCounts.get(tag) || 0) + 1);
    }
  }

  function retract(snippet) {
    const langLeft = (langCounts.get(snippet.lang) || 0) - 1;
    if (langLeft > 0) langCounts.set(snippet.lang, langLeft);
    else langCounts.delete(snippet.lang);
    for (const tag of tagList(snippet)) {
      const left = (tagCounts.get(tag) || 0) - 1;
      if (left > 0) tagCounts.set(tag, left);
      else tagCounts.delete(tag);
    }
  }

  function put(snippet) {
    const old = items.get(snippet.ident);
    if (old !== undefined) retract(old);
    items.set(snippet.ident, snippet);
    offer(snippet);
  }

  function replace(old, snippet) {
    if (old.ident !== snippet.ident) throw new Error("identifier drift");
    retract(old);
    items.set(snippet.ident, snippet);
    offer(snippet);
  }

  function remove(ident) {
    const old = items.get(ident);
    if (old !== undefined) {
      items.delete(ident);
      retract(old);
    }
    return old;
  }

  function restore(ident, snippet) {
    if (snippet === null) {
      remove(ident);
    } else if (items.has(ident)) {
      replace(items.get(ident), snippet);
    } else {
      put(snippet);
    }
  }

  function list() {
    return Array.from(items.keys()).sort((a, b) => a - b).map((key) => items.get(key));
  }

  return {
    contains: (ident) => items.has(ident),
    get: (ident) => (items.has(ident) ? items.get(ident) : undefined),
    put, replace, remove, restore, list,
    count: () => items.size,
    aggregate: () => ({ total: items.size, langs: langCounts.size, tags: tagCounts.size }),
  };
}

module.exports = { createRegistry };
