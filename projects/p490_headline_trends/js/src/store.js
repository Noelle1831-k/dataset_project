"use strict";
// Article container, clock and insertion/removal primitives.

class Article {
  constructor(ident, category, sentiment, views, title, createdAt) {
    this.ident = ident;
    this.category = category;
    this.sentiment = sentiment;
    this.views = views;
    this.reactions = 0;
    this.title = title;
    this.createdAt = createdAt;
  }

  clone() {
    const copy = new Article(this.ident, this.category, this.sentiment,
      this.views, this.title, this.createdAt);
    copy.reactions = this.reactions;
    return copy;
  }
}

class Store {
  constructor() {
    this.articles = new Map();
    this.clock = 0;
  }

  tick() {
    this.clock += 1;
    return this.clock;
  }

  get(ident) {
    const article = this.articles.get(ident);
    return article === undefined ? null : article;
  }

  has(ident) {
    return this.articles.has(ident);
  }

  insert(article) {
    this.articles.set(article.ident, article);
  }

  remove(ident) {
    if (this.articles.has(ident)) {
      this.articles.delete(ident);
      return true;
    }
    return false;
  }

  size() {
    return this.articles.size;
  }

  values() {
    return Array.from(this.articles.values());
  }
}

module.exports = { Article, Store };
