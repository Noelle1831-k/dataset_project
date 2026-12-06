"use strict";

const { THEMES } = require("./parser");


function scene_words(story) {
  const words = [];
  const keys = Object.keys(story.scenes);
  for (let i = 0; i < keys.length; i += 1) {
    words.push(story.scenes[keys[i]].words);
  }
  return words;
}


function total_words(story) {
  let total = 0;
  const keys = Object.keys(story.scenes);
  for (let i = 0; i < keys.length; i += 1) {
    total += story.scenes[keys[i]].words;
  }
  return total;
}


function quiz_points(story) {
  let points = 0;
  const keys = Object.keys(story.scenes);
  for (let i = 0; i < keys.length; i += 1) {
    const scene = story.scenes[keys[i]];
    points += scene.qcount * scene.difficulty;
  }
  return points;
}


function theme_points(story) {
  let points = 0;
  const keys = Object.keys(story.scenes);
  for (let i = 0; i < keys.length; i += 1) {
    points += THEMES[story.scenes[keys[i]].theme];
  }
  return points;
}


function find_scenes(state, theme, min_words) {
  const matches = [];
  const story_keys = Object.keys(state.stories);
  for (let i = 0; i < story_keys.length; i += 1) {
    const story = state.stories[story_keys[i]];
    const scene_keys = Object.keys(story.scenes);
    for (let j = 0; j < scene_keys.length; j += 1) {
      const scene = story.scenes[scene_keys[j]];
      if (scene.theme === theme && scene.words >= min_words) {
        matches.push({ story: story.id, scene: scene.id, words: scene.words });
      }
    }
  }
  matches.sort((a, b) => {
    if (a.words !== b.words) {
      return b.words - a.words;
    }
    if (a.story !== b.story) {
      return a.story < b.story ? -1 : 1;
    }
    if (a.scene !== b.scene) {
      return a.scene < b.scene ? -1 : 1;
    }
    return 0;
  });
  return matches;
}


function stories_with_theme(state, theme) {
  const found = [];
  const keys = Object.keys(state.stories);
  for (let i = 0; i < keys.length; i += 1) {
    const story = state.stories[keys[i]];
    const scene_keys = Object.keys(story.scenes);
    for (let j = 0; j < scene_keys.length; j += 1) {
      if (story.scenes[scene_keys[j]].theme === theme) {
        found.push(story.id);
        break;
      }
    }
  }
  found.sort();
  return found;
}

module.exports = { scene_words, total_words, quiz_points, theme_points, find_scenes, stories_with_theme };
