"use strict";

const query = require("./query");
const ranking = require("./ranking");

function compute(books) {
  const count = books.length;
  if (count === 0) {
    return { count: 0, pages: 0, avg: 0, median: 0, high: 0 };
  }
  let totalPages = 0;
  let totalRating = 0;
  let high = 0;
  for (const book of books) {
    totalPages += book.pages;
    totalRating += book.rating;
    if (book.rating >= 80) {
      high += 1;
    }
  }
  const ratings = ranking.sortedRatings(books);
  let median = 0;
  if (count % 2 === 1) {
    median = ratings[Math.floor(count / 2)];
  } else {
    const lower = ratings[count / 2 - 1];
    const upper = ratings[count / 2];
    median = Math.floor((lower + upper) / 2);
  }
  return {
    count: count,
    pages: totalPages,
    avg: Math.floor(totalRating / count),
    median: median,
    high: high
  };
}

function report(store, scope) {
  const books = query.collect(store, scope, 0, 10000);
  const stats = compute(books);
  const best = ranking.topBook(books);
  if (best === null) {
    return "REPORT " + scope + " 0 0 0 0 0 - -";
  }
  return "REPORT " + scope + " " + stats.count + " " + stats.pages + " " +
    stats.avg + " " + stats.median + " " + stats.high + " " +
    best.bookId + " " + best.title;
}

module.exports = { compute, report };
