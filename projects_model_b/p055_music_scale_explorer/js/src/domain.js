"use strict";

const PITCH_CLASSES = 12;
const MAX_STEPS = 12;
const MAX_SPAN = 48;
const DEFAULT_RATING = 500;
const MAX_RATING = 1000;

function createScale(scaleId, name, root, rating, steps) {
  return {
    scaleId,
    name,
    root,
    rating,
    steps: steps.slice(),
    pitchClasses() {
      const pitches = [];
      let cursor = this.root;
      for (const step of this.steps) {
        pitches.push(cursor % PITCH_CLASSES);
        cursor += step;
      }
      return pitches;
    },
    uniqueCount() {
      return new Set(this.pitchClasses()).size;
    },
    span() {
      let total = 0;
      for (const step of this.steps) {
        total += step;
      }
      return total;
    },
    degrees() {
      return this.steps.length;
    },
    patternText() {
      return this.steps.join(",");
    },
    pitchesText() {
      return this.pitchClasses().join(",");
    },
    copyWith(updates) {
      return createScale(
        this.scaleId,
        updates.name !== undefined ? updates.name : this.name,
        updates.root !== undefined ? updates.root : this.root,
        updates.rating !== undefined ? updates.rating : this.rating,
        updates.pattern !== undefined ? updates.pattern : this.steps
      );
    },
    toState() {
      return {
        id: this.scaleId,
        name: this.name,
        root: this.root,
        rating: this.rating,
        steps: this.steps.slice(),
      };
    },
  };
}

function buildScale(fields) {
  return createScale(
    fields.id,
    fields.name,
    fields.root,
    fields.rating !== undefined ? fields.rating : DEFAULT_RATING,
    fields.pattern
  );
}

function changedScale(scale, updates) {
  return scale.copyWith(updates);
}

function scaleFromState(state) {
  return createScale(
    state.id,
    state.name,
    state.root,
    state.rating,
    state.steps
  );
}

module.exports = {
  PITCH_CLASSES,
  MAX_STEPS,
  MAX_SPAN,
  DEFAULT_RATING,
  MAX_RATING,
  createScale,
  buildScale,
  changedScale,
  scaleFromState,
};
