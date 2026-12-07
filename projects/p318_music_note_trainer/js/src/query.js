"use strict";

function targetPitch(note, interval) {
  return (note + interval) % 12;
}

function isCorrectAnswer(item, pitch) {
  return pitch === targetPitch(item.note, item.interval);
}

function find(store, exerciseId) {
  return store.get(exerciseId);
}

function inDifficultyRange(item, low, high) {
  return item.difficulty >= low && item.difficulty <= high;
}

function matching(store, low, high) {
  const result = [];
  for (const item of store.values()) {
    if (inDifficultyRange(item, low, high)) {
      result.push(item);
    }
  }
  return result;
}

function countMatching(store, low, high) {
  let total = 0;
  for (const item of store.values()) {
    if (inDifficultyRange(item, low, high)) {
      total += 1;
    }
  }
  return total;
}

module.exports = { targetPitch, isCorrectAnswer, find,
  inDifficultyRange, matching, countMatching };
