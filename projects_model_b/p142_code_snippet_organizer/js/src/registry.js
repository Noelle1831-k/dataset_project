"use strict";

// Indexed snippet store with a language tally kept in lock-step.
function createRegistry() {
  const items = new Map();
  const langs = new Map();

  function release(lang) {
    const left = (langs.get(lang) || 0) - 1;
    if (left <= 0) {
      langs.delete(lang);
    } else {
      langs.set(lang, left);
    }
  }

  function put(snippet) {
    const previous = items.get(snippet.sid);
    if (previous !== undefined) {
      release(previous.lang);
    }
    items.set(snippet.sid, snippet);
    langs.set(snippet.lang, (langs.get(snippet.lang) || 0) + 1);
    return previous === undefined ? null : previous;
  }

  function remove(sid) {
    const previous = items.get(sid);
    if (previous === undefined) {
      return null;
    }
    items.delete(sid);
    release(previous.lang);
    return previous;
  }

  return {
    get(sid) {
      const found = items.get(sid);
      return found === undefined ? null : found;
    },
    has(sid) {
      return items.has(sid);
    },
    count() {
      return items.size;
    },
    put,
    remove,
    langCount(lang) {
      return langs.get(lang) || 0;
    },
    langPairs() {
      const pairs = Array.from(langs.entries());
      pairs.sort((left, right) => (left[0] < right[0] ? -1 : left[0] > right[0] ? 1 : 0));
      return pairs;
    },
    records() {
      return Array.from(items.values());
    },
  };
}

module.exports = { createRegistry };
