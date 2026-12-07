// Factory-backed indexed repository with aggregate language counters.
const { LANGS } = require("./domain");

function createRegistry() {
  const items = new Map();
  const langCounts = { c: 0, cpp: 0, js: 0, py: 0 };
  let sequence = 0;

  function nextSeq() {
    sequence += 1;
    return sequence;
  }

  function put(snippet) {
    const previous = items.get(snippet.ident);
    if (previous !== undefined) langCounts[previous.lang] -= 1;
    items.set(snippet.ident, snippet);
    langCounts[snippet.lang] += 1;
  }

  function remove(ident) {
    const previous = items.get(ident);
    if (previous !== undefined) {
      langCounts[previous.lang] -= 1;
      items.delete(ident);
    }
    return previous;
  }

  function get(ident) {
    return items.get(ident);
  }

  function contains(ident) {
    return items.has(ident);
  }

  function count() {
    return items.size;
  }

  function langCount(lang) {
    return langCounts[lang] || 0;
  }

  function allItems() {
    return Array.from(items.keys()).sort().map((key) => items.get(key));
  }

  function totalLoc() {
    let total = 0;
    for (const snippet of items.values()) total += snippet.loc;
    return total;
  }

  function totalCyclo() {
    let total = 0;
    for (const snippet of items.values()) total += snippet.cyclo;
    return total;
  }

  return { nextSeq, put, remove, get, contains, count, langCount,
    allItems, totalLoc, totalCyclo, languages: LANGS };
}

module.exports = { createRegistry };
