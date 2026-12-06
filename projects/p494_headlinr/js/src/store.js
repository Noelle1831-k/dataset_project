"use strict";

const DEFAULT_WEIGHT = 5;

class Article {
  constructor(aid, topic, source, score, words, bookmarked) {
    this.aid = aid;
    this.topic = topic;
    this.source = source;
    this.score = score;
    this.words = words;
    this.bookmarked = bookmarked;
  }

  clone() {
    return new Article(this.aid, this.topic, this.source, this.score, this.words, this.bookmarked);
  }
}

class Store {
  constructor() {
    this.articles = new Map();
    this.order = [];
    this.topicW = new Map();
    this.sourceW = new Map();
    this.bookmarkCount = 0;
  }

  reset() {
    this.articles = new Map();
    this.order = [];
    this.topicW = new Map();
    this.sourceW = new Map();
    this.bookmarkCount = 0;
  }

  has(aid) {
    return this.articles.has(aid);
  }

  get(aid) {
    if (!this.articles.has(aid)) {
      return null;
    }
    return this.articles.get(aid);
  }

  allIds() {
    const ids = Array.from(this.articles.keys());
    ids.sort();
    return ids;
  }

  size() {
    return this.articles.size;
  }

  insert(article) {
    if (this.articles.has(article.aid)) {
      return false;
    }
    this.articles.set(article.aid, article);
    this.order.push(article.aid);
    if (article.bookmarked) {
      this.bookmarkCount += 1;
    }
    return true;
  }

  remove(aid) {
    const art = this.get(aid);
    if (art === null) {
      return null;
    }
    this.articles.delete(aid);
    const idx = this.order.indexOf(aid);
    if (idx >= 0) {
      this.order.splice(idx, 1);
    }
    if (art.bookmarked) {
      this.bookmarkCount -= 1;
    }
    return art;
  }

  topicWeight(topic) {
    if (!this.topicW.has(topic)) {
      return DEFAULT_WEIGHT;
    }
    return this.topicW.get(topic);
  }

  sourceWeight(source) {
    if (!this.sourceW.has(source)) {
      return DEFAULT_WEIGHT;
    }
    return this.sourceW.get(source);
  }

  setTopicWeight(topic, weight) {
    let old = null;
    if (this.topicW.has(topic)) {
      old = this.topicW.get(topic);
    }
    this.topicW.set(topic, weight);
    return old;
  }

  setSourceWeight(source, weight) {
    let old = null;
    if (this.sourceW.has(source)) {
      old = this.sourceW.get(source);
    }
    this.sourceW.set(source, weight);
    return old;
  }

  dropTopicWeight(topic) {
    if (!this.topicW.has(topic)) {
      return null;
    }
    const old = this.topicW.get(topic);
    this.topicW.delete(topic);
    return old;
  }

  dropSourceWeight(source) {
    if (!this.sourceW.has(source)) {
      return null;
    }
    const old = this.sourceW.get(source);
    this.sourceW.delete(source);
    return old;
  }

  distinctTopics() {
    const seen = new Set();
    for (const art of this.articles.values()) {
      seen.add(art.topic);
    }
    return seen.size;
  }

  distinctSources() {
    const seen = new Set();
    for (const art of this.articles.values()) {
      seen.add(art.source);
    }
    return seen.size;
  }
}

module.exports = { Article, Store, DEFAULT_WEIGHT };
