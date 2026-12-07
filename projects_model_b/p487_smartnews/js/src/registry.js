"use strict";

function preferenceKey(user, topic) {
  return user + "\u0000" + topic;
}

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function createRegistry() {
  const articles = new Map();
  const prefs = new Map();

  return {
    articleCount() {
      return articles.size;
    },
    prefCount() {
      return prefs.size;
    },
    userCount() {
      const users = new Set();
      for (const pref of prefs.values()) users.add(pref.user);
      return users.size;
    },
    has(articleId) {
      return articles.has(articleId);
    },
    add(article) {
      if (articles.has(article.id)) return { ok: false, error: "DUPLICATE" };
      articles.set(article.id, article);
      return { ok: true };
    },
    get(articleId) {
      const article = articles.get(articleId);
      if (article === undefined) return { ok: false, error: "NOT_FOUND" };
      return { ok: true, article };
    },
    replace(article) {
      if (!articles.has(article.id)) return { ok: false, error: "NOT_FOUND" };
      articles.set(article.id, article);
      return { ok: true };
    },
    remove(articleId) {
      const found = this.get(articleId);
      if (!found.ok) return found;
      articles.delete(articleId);
      return found;
    },
    setPref(pref) {
      prefs.set(preferenceKey(pref.user, pref.topic), pref);
    },
    getPrefWeight(user, topic) {
      const pref = prefs.get(preferenceKey(user, topic));
      return pref === undefined ? 0 : pref.weight;
    },
    hasUser(user) {
      for (const pref of prefs.values()) {
        if (pref.user === user) return true;
      }
      return false;
    },
    articles() {
      return [...articles.values()].sort((a, b) => compareText(a.id, b.id));
    },
    prefs() {
      return [...prefs.values()].sort((a, b) =>
        compareText(a.user, b.user) || compareText(a.topic, b.topic));
    },
    snapshot() {
      return { articles: new Map(articles), prefs: new Map(prefs) };
    },
    restore(state) {
      articles.clear();
      prefs.clear();
      for (const [key, value] of state.articles) articles.set(key, value);
      for (const [key, value] of state.prefs) prefs.set(key, value);
    },
    topicCounts() {
      const counts = new Map();
      for (const article of articles.values()) {
        counts.set(article.topic, (counts.get(article.topic) || 0) + 1);
      }
      return counts;
    },
  };
}

module.exports = { createRegistry, preferenceKey, compareText };
