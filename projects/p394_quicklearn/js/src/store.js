"use strict";

const MAX_CARDS = 3000;

class Card {
  constructor(cid, category, difficulty, minutes, score, title) {
    this.cid = cid;
    this.category = category;
    this.difficulty = difficulty;
    this.minutes = minutes;
    this.score = score;
    this.title = title;
  }

  copy() {
    return new Card(this.cid, this.category, this.difficulty,
      this.minutes, this.score, this.title);
  }

  density() {
    if (this.minutes <= 0) {
      return 0;
    }
    return Math.floor((this.score * 1000) / this.minutes);
  }
}

class Store {
  constructor() {
    this.cards = [];
  }

  count() {
    return this.cards.length;
  }

  indexOf(cid) {
    let i = 0;
    while (i < this.cards.length) {
      if (this.cards[i].cid === cid) {
        return i;
      }
      i += 1;
    }
    return -1;
  }

  find(cid) {
    const idx = this.indexOf(cid);
    if (idx < 0) {
      return null;
    }
    return this.cards[idx];
  }

  insert(card) {
    if (this.cards.length >= MAX_CARDS) {
      return false;
    }
    this.cards.push(card);
    return true;
  }

  remove(cid) {
    const idx = this.indexOf(cid);
    if (idx < 0) {
      return null;
    }
    const removed = this.cards[idx];
    this.cards.splice(idx, 1);
    return removed;
  }

  clone() {
    return this.cards.map((card) => card.copy());
  }

  restore(snapshot) {
    this.cards = snapshot.map((card) => card.copy());
  }
}

module.exports = { Card, Store, MAX_CARDS };
