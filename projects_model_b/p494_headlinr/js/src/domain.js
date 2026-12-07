"use strict";

const QUALITY_MIN = 0;
const QUALITY_MAX = 100;
const LENGTH_MIN = 1;
const LENGTH_MAX = 100000;

function createArticle(id, topic, source, quality, length, seq = 0) {
  return { id, topic, source, quality, length, seq };
}

function copyArticle(article) {
  return createArticle(article.id, article.topic, article.source,
    article.quality, article.length, article.seq);
}

function validArticle(article) {
  if (!article) return false;
  if (!article.id || article.id.length > 24) return false;
  if (!article.topic || article.topic.length > 24) return false;
  if (!article.source || article.source.length > 24) return false;
  if (article.quality < QUALITY_MIN || article.quality > QUALITY_MAX) return false;
  if (article.length < LENGTH_MIN || article.length > LENGTH_MAX) return false;
  return article.seq >= 0;
}

function articleScore(article, preference) {
  const brevity = 1000 - Math.min(article.length, 1000);
  return preference * 1000000 + article.quality * 10000 + brevity;
}

module.exports = { createArticle, copyArticle, validArticle, articleScore };
