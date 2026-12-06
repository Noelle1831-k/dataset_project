"use strict";

function compareBooks(left, right) {
  const progress = left.progressBps();
  const otherProgress = right.progressBps();
  if (progress !== otherProgress) {
    return otherProgress - progress;
  }
  if (left.priority !== right.priority) {
    return right.priority - left.priority;
  }
  if (left.bookId < right.bookId) {
    return -1;
  }
  if (left.bookId > right.bookId) {
    return 1;
  }
  return 0;
}

function rankBooks(books, limit) {
  const ordered = books.slice().sort(compareBooks);
  const lines = [];
  let position = 1;
  for (const book of ordered) {
    if (position > limit) {
      break;
    }
    lines.push(
      `RANK ${position} ${book.bookId} ${book.progressBps()} ${book.priority}`
    );
    position += 1;
  }
  return lines;
}

function isBetter(left, right) {
  if (left.progressBps() !== right.progressBps()) {
    return left.progressBps() > right.progressBps();
  }
  if (left.priority !== right.priority) {
    return left.priority > right.priority;
  }
  return left.bookId < right.bookId;
}

module.exports = { compareBooks, rankBooks, isBetter };
