"use strict";

const { copyArticle } = require("./domain");

function createRegistry() {
  let items = {};
  let nextSeq = 1;

  function add(article) {
    article.seq = nextSeq;
    nextSeq += 1;
    items[article.id] = article;
    return article;
  }

  function get(id) {
    return items[id];
  }

  function remove(id) {
    const found = items[id];
    delete items[id];
    return found;
  }

  function values() {
    return Object.values(items);
  }

  function snapshot() {
    return { articles: values().map(copyArticle), nextSeq };
  }

  function restore(state) {
    items = {};
    for (const article of state.articles) {
      items[article.id] = copyArticle(article);
    }
    nextSeq = state.nextSeq;
  }

  function count() {
    return Object.keys(items).length;
  }

  return { add, get, remove, values, snapshot, restore, count };
}

module.exports = { createRegistry };
