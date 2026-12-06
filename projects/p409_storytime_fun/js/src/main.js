"use strict";

const fs = require("fs");
const mutations = require("./mutations");
const { stats_line } = require("./analytics");
const { History } = require("./history");
const { parse_int, tokenize, valid_id, valid_theme } = require("./parser");
const { find_scenes, quiz_points, total_words } = require("./query");
const { rank_stories, readiness } = require("./ranking");
const { get_story, init_state, scene_count } = require("./store");


function dispatch(state, history, tokens) {
  const cmd = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (cmd === "CREATE") {
    return mutations.create_story(state, history, args);
  }
  if (cmd === "ADD") {
    return mutations.add_scene(state, history, args);
  }
  if (cmd === "EDIT") {
    return mutations.edit_scene(state, history, args);
  }
  if (cmd === "QUIZ") {
    return mutations.attach_quiz(state, history, args);
  }
  if (cmd === "REMOVE") {
    return mutations.remove_scene(state, history, args);
  }
  if (cmd === "UNDO") {
    const depth = history.undo(state);
    if (depth === null) {
      return "ERR EMPTY";
    }
    return "UNDO " + String(depth);
  }
  if (cmd === "PLAY") {
    if (args.length !== 1 || !valid_id(args[0])) {
      return "ERR ARG";
    }
    const story = get_story(state, args[0]);
    if (story === undefined) {
      return "ERR NOENT";
    }
    return "PLAY " + story.id + " " + String(readiness(story)) + " " + String(total_words(story)) + " " +
      String(scene_count(story)) + " " + String(quiz_points(story));
  }
  if (cmd === "RANK") {
    if (args.length !== 1) {
      return "ERR ARG";
    }
    const limit = parse_int(args[0], 1, 10);
    if (limit === null) {
      return "ERR ARG";
    }
    const rows = rank_stories(state, limit);
    const lines = ["RANK " + String(rows.length)];
    for (let i = 0; i < rows.length; i += 1) {
      lines.push("R " + rows[i].id + " " + String(rows[i].score) + " " + String(rows[i].words));
    }
    lines.push("END");
    return lines.join("\n");
  }
  if (cmd === "STATS") {
    if (args.length !== 1 || !valid_id(args[0])) {
      return "ERR ARG";
    }
    const story = get_story(state, args[0]);
    if (story === undefined) {
      return "ERR NOENT";
    }
    return stats_line(story);
  }
  if (cmd === "FIND") {
    if (args.length !== 2 || !valid_theme(args[0])) {
      return "ERR ARG";
    }
    const floor = parse_int(args[1], 0, 5000);
    if (floor === null) {
      return "ERR ARG";
    }
    const matches = find_scenes(state, args[0], floor);
    const lines = ["FIND " + String(matches.length)];
    for (let i = 0; i < matches.length; i += 1) {
      lines.push("F " + matches[i].story + " " + matches[i].scene + " " + String(matches[i].words));
    }
    lines.push("END");
    return lines.join("\n");
  }
  if (cmd === "QUIT") {
    return null;
  }
  return "ERR CMD";
}


function main() {
  const state = init_state();
  const history = new History();
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split("\n");
  const out = [];
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    const output = dispatch(state, history, tokens);
    if (output === null) {
      break;
    }
    out.push(output);
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = main();

module.exports = { dispatch };
