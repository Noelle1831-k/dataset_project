"use strict";

function selectDocuments(documents, lang, grade) {
  return documents.filter((record) => {
    if (lang !== undefined && record.lang !== lang) return false;
    if (grade !== undefined && record.grade !== grade) return false;
    return true;
  });
}

function rankDocuments(documents) {
  return documents.slice().sort((left, right) => {
    if (left.score !== right.score) return right.score - left.score;
    if (left.ident < right.ident) return -1;
    if (left.ident > right.ident) return 1;
    return 0;
  });
}

function takeTop(documents, limit) {
  if (limit <= 0) return [];
  return documents.slice(0, limit);
}

module.exports = { selectDocuments, rankDocuments, takeTop };
