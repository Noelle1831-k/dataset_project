"use strict";

const STATUS_NAMES = ["unread", "reading", "read"];

class Book {
  constructor(bookId, title, total, genre, priority) {
    this.bookId = bookId;
    this.title = title;
    this.total = total;
    this.genre = genre;
    this.priority = priority;
    this.pagesRead = 0;
  }

  status() {
    if (this.pagesRead <= 0) {
      return 0;
    }
    if (this.pagesRead >= this.total) {
      return 2;
    }
    return 1;
  }

  statusName() {
    return STATUS_NAMES[this.status()];
  }

  progressBps() {
    if (this.total <= 0) {
      return 0;
    }
    return Math.floor((this.pagesRead * 10000) / this.total);
  }

  clone() {
    const copy = new Book(
      this.bookId, this.title, this.total, this.genre, this.priority
    );
    copy.pagesRead = this.pagesRead;
    return copy;
  }
}

class Store {
  constructor() {
    this.books = new Map();
    this.goal = 0;
  }

  add(book) {
    this.books.set(book.bookId, book);
  }

  get(bookId) {
    return this.books.get(bookId);
  }

  remove(bookId) {
    const current = this.books.get(bookId);
    this.books.delete(bookId);
    return current;
  }

  count() {
    return this.books.size;
  }

  snapshot() {
    return {
      books: Array.from(this.books.values()).map((book) => book.clone()),
      goal: this.goal,
    };
  }

  restore(snapshot) {
    this.books = new Map();
    for (const book of snapshot.books) {
      this.books.set(book.bookId, book.clone());
    }
    this.goal = snapshot.goal;
  }
}

module.exports = { Book, Store, STATUS_NAMES };
