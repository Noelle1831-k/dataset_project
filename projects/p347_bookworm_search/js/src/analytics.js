"use strict";

const ranking = require("./ranking");
const store = require("./store");

function formatBook(book) {
  return "BOOK " + book.id + "|" + book.title + "|" + book.author + "|" +
    book.year + "|" + book.rating + "|" + book.pages + "|" +
    store.tagStr(book) + "|" + ranking.score(book);
}

function medianPages(sortedPages) {
  const size = sortedPages.length;
  if (size === 0) {
    return 0;
  }
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) {
    return sortedPages[middle];
  }
  return Math.floor((sortedPages[middle - 1] + sortedPages[middle]) / 2);
}

function topTag(books) {
  const counts = new Map();
  for (let index = 0; index < books.length; index += 1) {
    const book = books[index];
    for (let tagIndex = 0; tagIndex < book.tags.length; tagIndex += 1) {
      const tag = book.tags[tagIndex];
      const prior = counts.has(tag) ? counts.get(tag) : 0;
      counts.set(tag, prior + 1);
    }
  }
  const keys = Array.from(counts.keys()).sort();
  let bestTag = "-";
  let bestCount = 0;
  for (let index = 0; index < keys.length; index += 1) {
    const tag = keys[index];
    const value = counts.get(tag);
    if (value > bestCount) {
      bestCount = value;
      bestTag = tag;
    }
  }
  return bestTag;
}

function computeStats(books) {
  const stats = {
    count: books.length,
    totalPages: 0,
    avgRating: 0,
    medianPages: 0,
    minYear: 0,
    maxYear: 0,
    topTag: "-"
  };
  if (books.length === 0) {
    return stats;
  }
  const pages = [];
  let ratingSum = 0;
  let minYear = books[0].year;
  let maxYear = books[0].year;
  for (let index = 0; index < books.length; index += 1) {
    const book = books[index];
    stats.totalPages += book.pages;
    ratingSum += book.rating;
    pages.push(book.pages);
    if (book.year < minYear) {
      minYear = book.year;
    }
    if (book.year > maxYear) {
      maxYear = book.year;
    }
  }
  pages.sort((left, right) => left - right);
  stats.avgRating = Math.floor(ratingSum / books.length);
  stats.medianPages = medianPages(pages);
  stats.minYear = minYear;
  stats.maxYear = maxYear;
  stats.topTag = topTag(books);
  return stats;
}

function formatStats(stats) {
  return "STATS " + stats.count + "|" + stats.totalPages + "|" +
    stats.avgRating + "|" + stats.medianPages + "|" +
    stats.minYear + "|" + stats.maxYear + "|" + stats.topTag;
}

module.exports = {
  formatBook: formatBook,
  medianPages: medianPages,
  topTag: topTag,
  computeStats: computeStats,
  formatStats: formatStats
};
