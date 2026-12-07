"use strict";

function lowerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function percentile(values, percent) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const rank = Math.floor((percent * ordered.length + 99) / 100);
  return ordered[Math.max(0, rank - 1)];
}

function evaluateMetrics(books) {
  if (books.length === 0) {
    return { count: 0, mean_rating: 0, median_year: 0,
             p90_words: 0, spread: 0 };
  }
  let totalRating = 0;
  let maximumRating = books[0].rating;
  let minimumRating = books[0].rating;
  const years = [];
  const words = [];
  for (const book of books) {
    totalRating += book.rating;
    maximumRating = Math.max(maximumRating, book.rating);
    minimumRating = Math.min(minimumRating, book.rating);
    years.push(book.year);
    words.push(book.words);
  }
  return {
    count: books.length,
    mean_rating: Math.floor(totalRating / books.length),
    median_year: lowerMedian(years),
    p90_words: percentile(words, 90),
    spread: maximumRating - minimumRating,
  };
}

function renderBook(book, score) {
  return `RESULT ${book.id} ${score} ${book.title} ${book.author} ` +
         `${book.year} ${book.genre} ${book.words} ${book.rating}`;
}

function renderStats(report) {
  return `STATS count=${report.count} mean_rating=${report.mean_rating} ` +
         `median_year=${report.median_year} p90_words=${report.p90_words} ` +
         `spread=${report.spread}`;
}

function renderHeader(kind, count) {
  return `${kind} ${count}`;
}

module.exports = { evaluateMetrics, renderBook, renderStats, renderHeader };
