"use strict";

const MAX_STEPS = 64;
const MAX_HISTORY = 64;

class Store {
  constructor() {
    this.bpm = 120;
    this.shift = 0;
    this.steps = [];
    this.history = [];
  }

  count() {
    return this.steps.length;
  }

  isFull() {
    return this.steps.length >= MAX_STEPS;
  }

  indexOf(stepId) {
    for (let index = 0; index < this.steps.length; index += 1) {
      if (this.steps[index].id === stepId) {
        return index;
      }
    }
    return -1;
  }

  hasId(stepId) {
    return this.indexOf(stepId) >= 0;
  }

  get(stepId) {
    const index = this.indexOf(stepId);
    if (index < 0) {
      return null;
    }
    return this.steps[index];
  }

  snapshot() {
    const copy = [];
    for (const step of this.steps) {
      copy.push({ id: step.id, root: step.root, quality: step.quality, beats: step.beats, velocity: step.velocity });
    }
    return { bpm: this.bpm, shift: this.shift, steps: copy };
  }

  restore(snap) {
    this.bpm = snap.bpm;
    this.shift = snap.shift;
    this.steps = [];
    for (const step of snap.steps) {
      this.steps.push({ id: step.id, root: step.root, quality: step.quality, beats: step.beats, velocity: step.velocity });
    }
  }

  beatsTotal() {
    let total = 0;
    for (const step of this.steps) {
      total += step.beats;
    }
    return total;
  }
}

module.exports = { Store, MAX_STEPS, MAX_HISTORY };
