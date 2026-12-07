"use strict";

function scaledAverage(values) {
  if (values.length === 0) return 0;
  let total = 0;
  for (const value of values) total += value;
  return Math.floor((total * 100) / values.length);
}

function scaledMedian(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle] * 100;
  return Math.floor(((ordered[middle - 1] + ordered[middle]) * 100) / 2);
}

function nearestRank(values, percent) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  let rank = Math.floor((percent * ordered.length + 99) / 100);
  if (rank < 1) rank = 1;
  if (rank > ordered.length) rank = ordered.length;
  return ordered[rank - 1] * 100;
}

function createMetricsCalculator(registry) {
  function average(values) {
    return scaledAverage(values);
  }

  function median(values) {
    return scaledMedian(values);
  }

  function percentile(values, percent) {
    return nearestRank(values, percent);
  }

  function report(counters) {
    const books = registry.allBooks();
    const ratings = books.map((book) => book.rating);
    const shelfCounts = registry.shelfCounts();
    const lines = ["REPORT"];
    lines.push("books=" + books.length);
    lines.push("shelves=" + Object.keys(shelfCounts).length);
    lines.push("mutations=" + (counters.mutations === undefined ? 0 : counters.mutations));
    lines.push("history=" + (counters.history === undefined ? 0 : counters.history));
    lines.push("rated=" + ratings.length);
    lines.push("avg_rating_x100=" + scaledAverage(ratings));
    lines.push("median_rating_x100=" + scaledMedian(ratings));
    lines.push("p90_rating_x100=" + nearestRank(ratings, 90));
    lines.push("low_rated=" + ratings.filter((value) => value < 3).length);
    for (const shelf of Object.keys(shelfCounts).sort()) {
      const members = books.filter((book) => book.shelf === shelf);
      lines.push("SHELF name=" + shelf + " count=" + members.length +
        " avg_rating_x100=" + scaledAverage(members.map((book) => book.rating)));
    }
    return lines;
  }

  return { average, median, percentile, report };
}

module.exports = { createMetricsCalculator, scaledAverage, scaledMedian, nearestRank };
