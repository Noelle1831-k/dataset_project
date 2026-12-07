"use strict";

class Item {
  constructor(ident, title, category, year, rating) {
    this.ident = ident;
    this.title = title;
    this.category = category;
    this.year = year;
    this.rating = rating;
    this.bookmark = 0;
    this.highlight = 0;
    this.notes = [];
  }

  clone() {
    const copied = new Item(this.ident, this.title, this.category, this.year, this.rating);
    copied.bookmark = this.bookmark;
    copied.highlight = this.highlight;
    copied.notes = this.notes.slice();
    return copied;
  }

  noteCount() {
    return this.notes.length;
  }
}

class Store {
  constructor(capacity = 256) {
    this.capacity = capacity;
    this.items = new Map();
  }

  count() {
    return this.items.size;
  }

  find(ident) {
    return this.items.get(ident);
  }

  exists(ident) {
    return this.items.has(ident);
  }

  insert(item) {
    if (this.items.size >= this.capacity) {
      return false;
    }
    this.items.set(item.ident, item);
    return true;
  }

  remove(ident) {
    if (!this.items.has(ident)) {
      return false;
    }
    return this.items.delete(ident);
  }

  cloneData() {
    const data = new Map();
    for (const entry of this.items) {
      data.set(entry[0], entry[1].clone());
    }
    return data;
  }

  restoreData(data) {
    this.items = new Map();
    for (const entry of data) {
      this.items.set(entry[0], entry[1].clone());
    }
  }

  allItems() {
    return Array.from(this.items.values());
  }

  selected(category) {
    const result = [];
    for (const item of this.items.values()) {
      if (category === undefined || item.category.toLowerCase() === category.toLowerCase()) {
        result.push(item);
      }
    }
    return result;
  }
}

module.exports = { Item, Store };
