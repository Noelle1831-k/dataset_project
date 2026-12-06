"use strict";

function score(book) {
  let total = book.rating * 2;
  if (book.year >= 2000) {
    total += (book.year - 2000) * 5;
  }
  if (book.pages >= 300) {
    total += 20;
  } else {
    total += Math.floor(book.pages / 15);
  }
  return total;
}

function compare(left, right) {
  const leftScore = score(left);
  const rightScore = score(right);
  if (leftScore !== rightScore) {
    return leftScore > rightScore ? -1 : 1;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function rankBooks(books) {
  const ordered = books.slice();
  ordered.sort(compare);
  return ordered;
}

function topBooks(books, limit) {
  const ordered = rankBooks(books);
  let bound = limit;
  if (bound > ordered.length) {
    bound = ordered.length;
  }
  return ordered.slice(0, bound);
}

function rankLines(books) {
  const lines = [];
  const ordered = rankBooks(books);
  let position = 1;
  for (let index = 0; index < ordered.length; index += 1) {
    const book = ordered[index];
    lines.push("RANK " + position + "|" + book.id + "|" + score(book));
    position += 1;
  }
  return lines;
}

module.exports = {
  score: score,
  compare: compare,
  rankBooks: rankBooks,
  topBooks: topBooks,
  rankLines: rankLines
};
