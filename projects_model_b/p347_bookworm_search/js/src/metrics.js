"use strict";

const { LexError, parsePairs } = require("./lexer");
const { statusField } = require("./domain");

function nearestRank(sortedValues, rank) {
  const count = sortedValues.length;
  let index = Math.floor((rank * count + 99) / 100) - 1;
  if (index < 0) index = 0;
  if (index >= count) index = count - 1;
  return sortedValues[index];
}

function median(sortedValues) {
  const count = sortedValues.length;
  const mid = Math.floor(count / 2);
  if (count % 2 === 1) return sortedValues[mid];
  return Math.floor((sortedValues[mid - 1] + sortedValues[mid]) / 2);
}

const OUTLIER_BAND = 200;

function evaluateMetrics(books) {
  if (books.length === 0) throw new LexError("EMPTY", "report");
  const ratings = books.map((book) => book.rating).sort((a, b) => a - b);
  const count = ratings.length;
  let total = 0;
  for (const value of ratings) total += value;
  const mean = Math.floor(total / count);
  const outliers = ratings.filter((value) => value < mean - OUTLIER_BAND || value > mean + OUTLIER_BAND).length;
  let pagesTotal = 0;
  for (const book of books) pagesTotal += book.pages;
  return {
    count: count,
    mean: mean,
    median: median(ratings),
    p90: nearestRank(ratings, 90),
    outliers: outliers,
    pages_total: pagesTotal,
    top_genre: topGenre(books),
  };
}

function topGenre(books) {
  const counts = new Map();
  for (const book of books) counts.set(book.genre, (counts.get(book.genre) || 0) + 1);
  if (counts.size === 0) return "-|0";
  let bestGenre = null;
  let bestHits = -1;
  for (const [genre, hits] of counts.entries()) {
    if (bestGenre === null || hits > bestHits || (hits === bestHits && genre < bestGenre)) {
      bestGenre = genre;
      bestHits = hits;
    }
  }
  return bestGenre + "|" + bestHits;
}

function renderReport(books) {
  const data = evaluateMetrics(books);
  return [
    "COUNT " + data.count,
    "RATING_MEAN " + data.mean,
    "RATING_MEDIAN " + data.median,
    "RATING_P90 " + data.p90,
    "OUTLIERS " + data.outliers,
    "PAGES_TOTAL " + data.pages_total,
    "TOP_GENRE " + data.top_genre,
  ];
}

function selectPopulation(books, tokens) {
  const pairs = parsePairs(tokens, ["genre", "status"]);
  const genre = pairs.genre === undefined ? "" : pairs.genre.trim().toLowerCase();
  const status = pairs.status === undefined ? "" : pairs.status.trim().toLowerCase();
  if (pairs.genre !== undefined && !genre) throw new LexError("BAD_ARG", "genre");
  const chosen = books.filter((book) => {
    if (genre && book.genre !== genre) return false;
    if (status && book.status !== statusField(status)) return false;
    return true;
  });
  if (chosen.length === 0) throw new LexError("EMPTY", "report");
  return chosen;
}

module.exports = { nearestRank, median, evaluateMetrics, renderReport, selectPopulation };
