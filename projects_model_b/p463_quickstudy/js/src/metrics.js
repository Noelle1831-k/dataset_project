"use strict";

// Integer statistical rollups and canonical output formatters.

function computeReport(records) {
  const stats = {
    count: 0, pages: 0, minutes: 0, mean_rating: 0,
    median_rating: 0, min_rating: 0, max_rating: 0,
  };
  const count = records.length;
  if (count === 0) {
    return stats;
  }
  let pages = 0;
  let minutes = 0;
  let total = 0;
  const ratings = [];
  for (const record of records) {
    pages += record.pages;
    minutes += record.minutes;
    total += record.rating;
    ratings.push(record.rating);
  }
  ratings.sort((left, right) => left - right);
  const middle = Math.floor(count / 2);
  const median = count % 2 === 1
    ? ratings[middle]
    : Math.floor((ratings[middle - 1] + ratings[middle]) / 2);
  stats.count = count;
  stats.pages = pages;
  stats.minutes = minutes;
  stats.mean_rating = Math.floor(total / count);
  stats.median_rating = median;
  stats.min_rating = ratings[0];
  stats.max_rating = ratings[count - 1];
  return stats;
}

function formatRow(record) {
  return `ROW id=${record.sid} title=${record.title} category=${record.category} pages=${record.pages} rating=${record.rating} minutes=${record.minutes}`;
}

function formatRank(position, record) {
  return `RANK ${position} id=${record.sid} rating=${record.rating}`;
}

function formatReport(stats) {
  return `REPORT count=${stats.count} pages=${stats.pages} minutes=${stats.minutes} mean_rating=${stats.mean_rating} median_rating=${stats.median_rating} min_rating=${stats.min_rating} max_rating=${stats.max_rating}`;
}

module.exports = { computeReport, formatRow, formatRank, formatReport };
