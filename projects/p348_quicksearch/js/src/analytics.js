"use strict";

function topAuthor(state) {
  const totals = new Map();
  for (const book of state.books) {
    const current = totals.get(book.author) || [0, 0];
    current[0] += 1;
    current[1] += book.score;
    totals.set(book.author, current);
  }
  let best = null;
  for (const [author, current] of totals) {
    const count = current[0];
    const total = current[1];
    if (best === null) {
      best = [author, count, total];
    } else if (count > best[1]) {
      best = [author, count, total];
    } else if (count === best[1] && total > best[2]) {
      best = [author, count, total];
    } else if (count === best[1] && total === best[2] && author < best[0]) {
      best = [author, count, total];
    }
  }
  return best === null ? "-" : best[0];
}

function computeStats(state) {
  const books = state.books;
  const count = books.length;
  const reading = state.reading.length;
  let total = 0;
  for (const book of books) {
    total += book.score;
  }
  const mean = count > 0 ? Math.floor(total / count) : 0;
  const scores = books.map((book) => book.score).sort((a, b) => a - b);
  const median = count > 0 ? scores[Math.floor((count - 1) / 2)] : 0;
  const author = topAuthor(state);
  return { count, reading, total, mean, median, author };
}

function formatStats(state) {
  const stats = computeStats(state);
  return "STATS books=" + stats.count +
    " reading=" + stats.reading +
    " total_score=" + stats.total +
    " mean_score=" + stats.mean +
    " median_score=" + stats.median +
    " top_author=" + stats.author;
}

module.exports = { topAuthor, computeStats, formatStats };
