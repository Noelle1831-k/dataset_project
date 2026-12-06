"use strict";
const st = require("./store");

function listTopic(catalog, topic) {
  if (typeof topic !== "string" || topic.length === 0) {
    return "ERR ARG LIST";
  }
  const matches = [];
  catalog.articles.forEach((article) => {
    if (article.topic === topic) {
      matches.push(article);
    }
  });
  if (matches.length === 0) {
    return "LIST EMPTY";
  }
  matches.sort((left, right) => (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
  const parts = [];
  for (let i = 0; i < matches.length; i += 1) {
    const article = matches[i];
    parts.push(article.id + ":" + article.quality + ":" + article.freshness);
  }
  return "LIST " + parts.join(" ");
}

function countByTopic(catalog) {
  const counts = new Map();
  catalog.articles.forEach((article) => {
    const topic = article.topic;
    if (counts.has(topic)) {
      counts.set(topic, counts.get(topic) + 1);
    } else {
      counts.set(topic, 1);
    }
  });
  return counts;
}

function countByAuthor(catalog) {
  const counts = new Map();
  catalog.articles.forEach((article) => {
    const author = article.author;
    counts.set(author, (counts.get(author) || 0) + 1);
  });
  return counts;
}

function distinctUsers(catalog) {
  const users = new Set();
  catalog.prefs.forEach((entry) => {
    users.add(entry.user);
  });
  return users.size;
}

function totalReads(catalog) {
  let total = 0;
  catalog.articles.forEach((article) => {
    total += article.reads;
  });
  return total;
}

function topicOf(catalog, articleId) {
  const article = st.findArticle(catalog, articleId);
  if (article === null) {
    return null;
  }
  return article.topic;
}

module.exports = {
  listTopic,
  countByTopic,
  countByAuthor,
  distinctUsers,
  totalReads,
  topicOf,
};
