"use strict";

const fs = require("fs");
const { computeStats, formatStats } = require("./analytics");
const { History } = require("./history");
const { addTrack, updateTrack, deleteTrack } = require("./mutations");
const { commandName, tokenize, parseGenre, parseField, parseId } = require("./parser");
const { classify, ranked } = require("./ranking");
const { Store } = require("./store");

function runAdd(store, history, args) {
  const track = addTrack(store, history, args);
  if (typeof track === "string") {
    return track;
  }
  const prediction = classify(track);
  return "OK ADD " + track.id + " " + prediction.genre + " " +
    prediction.confidence;
}

function runUpdate(store, history, args) {
  const track = updateTrack(store, history, args);
  if (typeof track === "string") {
    return track;
  }
  const prediction = classify(track);
  return "OK UPDATE " + track.id + " " + prediction.genre + " " +
    prediction.confidence;
}

function runPredict(store, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const trackId = parseId(args[0]);
  if (trackId === null) {
    return ["ERR RANGE"];
  }
  const track = store.get(trackId);
  if (track === null) {
    return ["ERR NOT_FOUND"];
  }
  const prediction = classify(track);
  return ["PREDICT " + track.id + " " + prediction.genre + " " +
    prediction.confidence + " " + prediction.runner + " " +
    prediction.margin];
}

function runRank(store, args) {
  if (args.length !== 2) {
    return ["ERR ARGS"];
  }
  let genreText = args[0].toLowerCase();
  if (genreText === "all") {
    genreText = "ALL";
  } else if (parseGenre(genreText) === null) {
    return ["ERR GENRE"];
  }
  const limit = parseField(args[1], 1, 100);
  if (limit === null) {
    return ["ERR RANGE"];
  }
  const rows = ranked(store, genreText, limit);
  const lines = ["RANK " + rows.length + " " + genreText];
  for (let i = 0; i < rows.length; i += 1) {
    const item = rows[i];
    lines.push("R " + (i + 1) + " " + item.track.id + " " +
      item.prediction.genre + " " + item.prediction.confidence);
  }
  return lines;
}

function handle(store, history, tokens) {
  const name = commandName(tokens);
  if (name === null) {
    return ["ERR UNKNOWN"];
  }
  const args = tokens.slice(1);
  if (name === "ADD") {
    return [runAdd(store, history, args)];
  }
  if (name === "UPDATE") {
    return [runUpdate(store, history, args)];
  }
  if (name === "DEL") {
    if (args.length !== 1) {
      return ["ERR ARGS"];
    }
    const result = deleteTrack(store, history, args);
    return [typeof result === "string" ? result : "OK DEL " + result];
  }
  if (name === "UNDO") {
    if (args.length !== 0) {
      return ["ERR ARGS"];
    }
    const result = history.undo(store);
    if (result === null) {
      return ["ERR EMPTY_HISTORY"];
    }
    return ["OK UNDO " + result[0] + " " + result[1]];
  }
  if (name === "PREDICT") {
    return runPredict(store, args);
  }
  if (name === "RANK") {
    return runRank(store, args);
  }
  if (args.length !== 0) {
    return ["ERR ARGS"];
  }
  return [formatStats(computeStats(store))];
}

function run() {
  const store = new Store();
  const history = new History();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  const replies = [];
  for (const rawLine of lines) {
    const line = rawLine.trim();
    if (!line) {
      continue;
    }
    const tokens = tokenize(line);
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    for (const reply of handle(store, history, tokens)) {
      replies.push(reply);
    }
  }
  const output = replies.length > 0 ? replies.join("\n") + "\n" : "";
  process.stdout.write(output);
  return 0;
}

run();
