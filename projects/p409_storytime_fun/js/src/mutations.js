"use strict";

const { MAX_SCENES, parse_int, valid_character, valid_id, valid_theme, valid_title } = require("./parser");
const { drop_scene, get_scene, get_story, insert_scene, insert_story, new_scene, new_story, scene_count } = require("./store");


function create_story(state, history, args) {
  if (args.length !== 4) {
    return "ERR ARG";
  }
  const [story_id, title, low_tok, high_tok] = args;
  if (!valid_id(story_id) || !valid_title(title)) {
    return "ERR ARG";
  }
  const low = parse_int(low_tok, 0, 12);
  const high = parse_int(high_tok, 0, 12);
  if (low === null || high === null || low > high) {
    return "ERR ARG";
  }
  if (get_story(state, story_id) !== undefined) {
    return "ERR DUP";
  }
  history.push(state);
  insert_story(state, new_story(story_id, title, low, high));
  return "OK CREATE " + story_id;
}


function add_scene(state, history, args) {
  if (args.length !== 5) {
    return "ERR ARG";
  }
  const [story_id, scene_id, theme, character, words_tok] = args;
  if (!valid_id(story_id) || !valid_id(scene_id)) {
    return "ERR ARG";
  }
  if (!valid_theme(theme) || !valid_character(character)) {
    return "ERR ARG";
  }
  const words = parse_int(words_tok, 1, 5000);
  if (words === null) {
    return "ERR ARG";
  }
  const story = get_story(state, story_id);
  if (story === undefined) {
    return "ERR NOENT";
  }
  if (get_scene(story, scene_id) !== undefined) {
    return "ERR DUP";
  }
  if (scene_count(story) >= MAX_SCENES) {
    return "ERR CAP";
  }
  history.push(state);
  insert_scene(story, new_scene(scene_id, theme, character, words));
  return "OK ADD " + story_id + " " + scene_id;
}


function edit_scene(state, history, args) {
  if (args.length !== 3) {
    return "ERR ARG";
  }
  const [story_id, scene_id, words_tok] = args;
  if (!valid_id(story_id) || !valid_id(scene_id)) {
    return "ERR ARG";
  }
  const words = parse_int(words_tok, 1, 5000);
  if (words === null) {
    return "ERR ARG";
  }
  const story = get_story(state, story_id);
  if (story === undefined) {
    return "ERR NOENT";
  }
  const scene = get_scene(story, scene_id);
  if (scene === undefined) {
    return "ERR NOENT";
  }
  history.push(state);
  scene.words = words;
  return "OK EDIT " + story_id + " " + scene_id + " " + String(words);
}


function attach_quiz(state, history, args) {
  if (args.length !== 4) {
    return "ERR ARG";
  }
  const [story_id, scene_id, q_tok, d_tok] = args;
  if (!valid_id(story_id) || !valid_id(scene_id)) {
    return "ERR ARG";
  }
  const qcount = parse_int(q_tok, 1, 10);
  const difficulty = parse_int(d_tok, 1, 5);
  if (qcount === null || difficulty === null) {
    return "ERR ARG";
  }
  const story = get_story(state, story_id);
  if (story === undefined) {
    return "ERR NOENT";
  }
  const scene = get_scene(story, scene_id);
  if (scene === undefined) {
    return "ERR NOENT";
  }
  if (scene.words < 100) {
    return "ERR RULE";
  }
  history.push(state);
  scene.qcount = qcount;
  scene.difficulty = difficulty;
  return "OK QUIZ " + story_id + " " + scene_id + " " + String(qcount) + " " + String(difficulty);
}


function remove_scene(state, history, args) {
  if (args.length !== 2) {
    return "ERR ARG";
  }
  const [story_id, scene_id] = args;
  if (!valid_id(story_id) || !valid_id(scene_id)) {
    return "ERR ARG";
  }
  const story = get_story(state, story_id);
  if (story === undefined) {
    return "ERR NOENT";
  }
  if (get_scene(story, scene_id) === undefined) {
    return "ERR NOENT";
  }
  history.push(state);
  drop_scene(story, scene_id);
  return "OK REMOVE " + story_id + " " + scene_id;
}

module.exports = { create_story, add_scene, edit_scene, attach_quiz, remove_scene };
