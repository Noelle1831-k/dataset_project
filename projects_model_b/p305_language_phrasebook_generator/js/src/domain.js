"use strict";

function createPhrase(pid, text, category, level) {
  return { pid, text, category, level, attempts: 0, correct: 0 };
}

function createBook(bookId, level, goal) {
  return { bookId, level, goal, phrases: [], nextPid: 1 };
}

function cloneBook(book) {
  const phrases = book.phrases.map((phrase) => createPhrase(
    phrase.pid, phrase.text, phrase.category, phrase.level
  ));
  phrases.forEach((phrase, index) => {
    phrase.attempts = book.phrases[index].attempts;
    phrase.correct = book.phrases[index].correct;
  });
  return {
    bookId: book.bookId,
    level: book.level,
    goal: book.goal,
    phrases,
    nextPid: book.nextPid
  };
}

function findPhrase(book, pid) {
  for (const phrase of book.phrases) {
    if (phrase.pid === pid) return phrase;
  }
  return null;
}

module.exports = { createPhrase, createBook, cloneBook, findPhrase };
