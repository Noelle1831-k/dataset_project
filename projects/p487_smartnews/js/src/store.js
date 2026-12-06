"use strict";
const MAX_ARTICLES = 128;
const MAX_PREFS = 128;
const DEFAULT_WEIGHT = 3000;
const FRESH_CAP = 10000;

function newStore() {
  return { articles: new Map(), prefs: new Map(), nowMs: 0 };
}

function articleCount(store) {
  return store.articles.size;
}

function prefCount(store) {
  return store.prefs.size;
}

function prefKey(user, topic) {
  return user + "\u0000" + topic;
}

function findArticle(store, articleId) {
  if (store.articles.has(articleId)) {
    return store.articles.get(articleId);
  }
  return null;
}

function findPref(store, user, topic) {
  const key = prefKey(user, topic);
  if (store.prefs.has(key)) {
    return store.prefs.get(key);
  }
  return null;
}

function prefWeight(store, user, topic) {
  const entry = findPref(store, user, topic);
  if (entry === null) {
    return DEFAULT_WEIGHT;
  }
  return entry.weight;
}

function makePref(user, topic, weight) {
  return { user, topic, weight };
}

function cloneState(store) {
  const articles = new Map();
  store.articles.forEach((article, key) => {
    articles.set(key, { ...article });
  });
  const prefs = new Map();
  store.prefs.forEach((entry, key) => {
    prefs.set(key, { ...entry });
  });
  return { articles, prefs, nowMs: store.nowMs };
}

function restoreState(store, snapshot) {
  store.articles = new Map();
  snapshot.articles.forEach((article, key) => {
    store.articles.set(key, { ...article });
  });
  store.prefs = new Map();
  snapshot.prefs.forEach((entry, key) => {
    store.prefs.set(key, { ...entry });
  });
  store.nowMs = snapshot.nowMs;
}

function sortedArticles(store) {
  const keys = [];
  store.articles.forEach((article, key) => {
    keys.push(key);
  });
  keys.sort();
  const result = [];
  for (let i = 0; i < keys.length; i += 1) {
    result.push(store.articles.get(keys[i]));
  }
  return result;
}

module.exports = {
  MAX_ARTICLES,
  MAX_PREFS,
  DEFAULT_WEIGHT,
  FRESH_CAP,
  newStore,
  articleCount,
  prefCount,
  findArticle,
  findPref,
  prefWeight,
  prefKey,
  makePref,
  cloneState,
  restoreState,
  sortedArticles,
};
