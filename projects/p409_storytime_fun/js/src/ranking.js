"use strict";

const { CHARACTERS } = require("./parser");
const { quiz_points, theme_points, total_words } = require("./query");


function readiness(story) {
  const words = total_words(story);
  const themes = theme_points(story);
  let chars = 0;
  const keys = Object.keys(story.scenes);
  for (let i = 0; i < keys.length; i += 1) {
    chars += CHARACTERS[story.scenes[keys[i]].character];
  }
  const quiz = quiz_points(story);
  const span = story.age_max - story.age_min;
  const raw = Math.floor(words / 20) + themes * 2 + chars * 3 + quiz * 2 + span * 2;
  if (raw > 100) {
    return 100;
  }
  return raw;
}


function rank_stories(state, limit) {
  const rows = [];
  const keys = Object.keys(state.stories);
  for (let i = 0; i < keys.length; i += 1) {
    const story = state.stories[keys[i]];
    rows.push({ id: story.id, score: readiness(story), words: total_words(story) });
  }
  rows.sort((a, b) => {
    if (a.score !== b.score) {
      return b.score - a.score;
    }
    if (a.words !== b.words) {
      return b.words - a.words;
    }
    if (a.id === b.id) {
      return 0;
    }
    return a.id < b.id ? -1 : 1;
  });
  return rows.slice(0, limit);
}

module.exports = { readiness, rank_stories };
