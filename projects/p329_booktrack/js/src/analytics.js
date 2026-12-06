"use strict";

const { ParseError, requireCount } = require("./parser");
const mutations = require("./mutations");

function median(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const count = ordered.length;
  if (count === 0) {
    return 0;
  }
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function recommendation(books) {
  const scores = new Map();
  for (const book of books) {
    let score = book.pagesRead * 2 + book.priority + 10;
    if (book.status() === 2) {
      score += 300;
    } else if (book.status() === 1) {
      score += 120;
    }
    scores.set(book.genre, (scores.get(book.genre) || 0) + score);
  }
  let bestGenre = "NONE";
  let bestScore = 0;
  const genres = Array.from(scores.keys()).sort();
  for (const genre of genres) {
    const score = scores.get(genre);
    if (score > bestScore) {
      bestGenre = genre;
      bestScore = score;
    }
  }
  return [bestGenre, bestScore];
}

function runStats(store, history, tokens) {
  if (tokens.length === 3 && tokens[1].toUpperCase() === "GOAL") {
    mutations.setGoal(store, history, [tokens[1], tokens[2]]);
  } else if (tokens.length !== 1) {
    throw new ParseError("ERR SYNTAX");
  }
  const books = Array.from(store.books.values());
  const counts = [0, 0, 0];
  let pagesRead = 0;
  let pagesTotal = 0;
  for (const book of books) {
    counts[book.status()] += 1;
    pagesRead += book.pagesRead;
    pagesTotal += book.total;
  }
  const completion = pagesTotal === 0 ? 0 : Math.floor((pagesRead * 10000) / pagesTotal);
  const goalBps = store.goal === 0 ? 0 : Math.floor((pagesRead * 10000) / store.goal);
  const count = books.length;
  const avgTotal = count === 0 ? 0 : Math.floor(pagesTotal / count);
  const avgProgress = count === 0 ? 0 : Math.floor(pagesRead / count);
  const medianTotal = median(books.map((book) => book.total));
  const [genre, score] = recommendation(books);
  return [
    `STATS books=${count} unread=${counts[0]} reading=${counts[1]} read=${counts[2]} pages_read=${pagesRead} pages_total=${pagesTotal} completion_bps=${completion} goal=${store.goal} goal_bps=${goalBps}`,
    `METRIC avg_total=${avgTotal} median_total=${medianTotal} avg_progress=${avgProgress}`,
    `RECOMMEND genre=${genre} score=${score}`,
  ];
}

module.exports = { median, recommendation, runStats };
