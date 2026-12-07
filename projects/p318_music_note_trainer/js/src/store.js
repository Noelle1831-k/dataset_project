"use strict";

class Exercise {
  constructor(exerciseId, note, interval, difficulty) {
    this.id = exerciseId;
    this.note = note;
    this.interval = interval;
    this.difficulty = difficulty;
    this.attempts = 0;
    this.correct = 0;
  }

  target() {
    return (this.note + this.interval) % 12;
  }
}

class Store {
  constructor() {
    this.items = new Map();
  }

  add(exercise) {
    if (this.items.has(exercise.id)) {
      return false;
    }
    this.items.set(exercise.id, exercise);
    return true;
  }

  get(exerciseId) {
    return this.items.get(exerciseId);
  }

  has(exerciseId) {
    return this.items.has(exerciseId);
  }

  remove(exerciseId) {
    const item = this.items.get(exerciseId);
    if (item === undefined) {
      return null;
    }
    this.items.delete(exerciseId);
    return item;
  }

  values() {
    return Array.from(this.items.values());
  }

  size() {
    return this.items.size;
  }
}

module.exports = { Exercise, Store };
