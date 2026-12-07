"use strict";

const MAX_BOOKS = 1024;
const MAX_SHELVES = 64;
const MAX_HISTORY = 64;

class Shelf {
  constructor(name, capacity) {
    this.name = name;
    this.capacity = capacity;
    this.active = true;
  }

  copy() {
    return new Shelf(this.name, this.capacity);
  }
}

class Book {
  constructor(bookId, shelf, rating, pages, title) {
    this.bookId = bookId;
    this.shelf = shelf;
    this.rating = rating;
    this.pages = pages;
    this.title = title;
    this.active = true;
  }

  copy() {
    return new Book(this.bookId, this.shelf, this.rating, this.pages, this.title);
  }
}

class Store {
  constructor() {
    this.shelves = new Map();
    this.books = new Map();
  }

  clone() {
    const saved = new Store();
    for (const shelf of this.shelves.values()) {
      saved.shelves.set(shelf.name, shelf.copy());
    }
    for (const book of this.books.values()) {
      saved.books.set(book.bookId, book.copy());
    }
    return saved;
  }

  restore(snapshot) {
    this.shelves = snapshot.shelves;
    this.books = snapshot.books;
  }

  activeBookCount() {
    return this.books.size;
  }

  shelfCount(name) {
    let total = 0;
    for (const book of this.books.values()) {
      if (book.active && book.shelf === name) {
        total += 1;
      }
    }
    return total;
  }

  findShelf(name) {
    const shelf = this.shelves.get(name);
    if (shelf !== undefined && shelf.active) {
      return shelf;
    }
    return null;
  }

  findBook(bookId) {
    const book = this.books.get(bookId);
    if (book !== undefined && book.active) {
      return book;
    }
    return null;
  }
}

module.exports = { MAX_BOOKS, MAX_SHELVES, MAX_HISTORY, Shelf, Book, Store };
