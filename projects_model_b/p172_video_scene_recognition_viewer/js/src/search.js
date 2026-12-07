"use strict";

function matches(scene, minScore, maxScore, label) {
  if (scene.score < minScore || scene.score > maxScore) {
    return false;
  }
  if (label !== null && scene.label !== label) {
    return false;
  }
  return true;
}

function orderKey(scene, mode) {
  if (mode === "score") {
    return [scene.score, scene.start, scene.ident];
  }
  if (mode === "id") {
    return [scene.ident, scene.start, scene.score];
  }
  return [scene.start, scene.score, scene.ident];
}

function compareKeys(left, right) {
  for (let index = 0; index < left.length; index += 1) {
    if (left[index] < right[index]) {
      return -1;
    }
    if (left[index] > right[index]) {
      return 1;
    }
  }
  return 0;
}

function filterScenes(scenes, minScore, maxScore, label, mode, order) {
  const selected = scenes.filter((scene) => matches(scene, minScore, maxScore, label));
  selected.sort((left, right) => {
    const comparison = compareKeys(orderKey(left, mode), orderKey(right, mode));
    return order === "desc" ? -comparison : comparison;
  });
  return selected;
}

function leaderboard(scenes, limit) {
  const ordered = scenes.slice().sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.start !== right.start) {
      return left.start - right.start;
    }
    return left.ident.localeCompare(right.ident);
  });
  return ordered.slice(0, limit);
}

module.exports = { matches, orderKey, filterScenes, leaderboard };
