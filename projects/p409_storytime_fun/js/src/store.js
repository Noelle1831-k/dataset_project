"use strict";

const { MAX_SCENES } = require("./parser");


function init_state() {
  return { stories: Object.create(null) };
}


function new_story(story_id, title, age_min, age_max) {
  return {
    id: story_id,
    title: title,
    age_min: age_min,
    age_max: age_max,
    scenes: Object.create(null),
  };
}


function new_scene(scene_id, theme, character, words) {
  return {
    id: scene_id,
    theme: theme,
    character: character,
    words: words,
    qcount: 0,
    difficulty: 0,
  };
}


function get_story(state, story_id) {
  return state.stories[story_id];
}


function get_scene(story, scene_id) {
  return story.scenes[scene_id];
}


function scene_count(story) {
  return Object.keys(story.scenes).length;
}


function scene_capacity(story) {
  return MAX_SCENES - scene_count(story);
}


function scene_list(story) {
  return Object.keys(story.scenes).map((key) => story.scenes[key]);
}


function all_stories(state) {
  return Object.keys(state.stories).map((key) => state.stories[key]);
}


function insert_story(state, story) {
  state.stories[story.id] = story;
}


function insert_scene(story, scene) {
  story.scenes[scene.id] = scene;
}


function drop_scene(story, scene_id) {
  delete story.scenes[scene_id];
}

module.exports = { init_state, new_story, new_scene, get_story, get_scene, scene_count, scene_capacity, scene_list, all_stories, insert_story, insert_scene, drop_scene };
