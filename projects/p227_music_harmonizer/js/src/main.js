const fs = require("fs");
const { statsLine } = require("./analytics");
const { History, commitOrRollback } = require("./history");
const { Store } = require("./store");
const {
  addNote,
  addTrack,
  deleteTrack,
  harmonizeTrack,
  normalizedSet,
  updateTrack,
} = require("./mutations");
const {
  fieldName,
  parseField,
  parseInteger,
  parseMode,
  parseRoot,
  parseStyle,
  styleName,
  tokenize,
  validId,
} = require("./parser");
const { allTracks, filterTracks, showTrack } = require("./query");
const { rankingLines } = require("./ranking");

function handleAdd(tokens, store, history) {
  if (tokens.length !== 6) {
    return ["ERR ARG_COUNT"];
  }
  const trackId = tokens[1];
  if (!validId(trackId)) {
    return ["ERR ID"];
  }
  const root = parseRoot(tokens[2]);
  if (root === null) {
    return ["ERR ROOT"];
  }
  const mode = parseMode(tokens[3]);
  if (mode === null) {
    return ["ERR MODE"];
  }
  const tempo = parseInteger(tokens[4]);
  if (tempo === null) {
    return ["ERR NUMBER"];
  }
  const level = parseInteger(tokens[5]);
  if (level === null) {
    return ["ERR NUMBER"];
  }
  history.push(store);
  const error = addTrack(store, trackId, root, mode, tempo, level);
  if (!commitOrRollback(history, error)) {
    return [error];
  }
  return ["ADDED " + trackId];
}

function handleNote(tokens, store, history) {
  if (tokens.length !== 4) {
    return ["ERR ARG_COUNT"];
  }
  const trackId = tokens[1];
  if (!validId(trackId)) {
    return ["ERR ID"];
  }
  const pitch = parseInteger(tokens[2]);
  if (pitch === null) {
    return ["ERR NUMBER"];
  }
  const duration = parseInteger(tokens[3]);
  if (duration === null) {
    return ["ERR NUMBER"];
  }
  if (pitch < 0 || pitch > 127) {
    return ["ERR PITCH"];
  }
  if (duration < 1 || duration > 16) {
    return ["ERR DURATION"];
  }
  history.push(store);
  const error = addNote(store, trackId, pitch, duration);
  if (!commitOrRollback(history, error)) {
    return [error];
  }
  return ["NOTED " + trackId + " " + store.find(trackId).noteCount()];
}

function handleHarmonize(tokens, store, history) {
  if (tokens.length !== 3) {
    return ["ERR ARG_COUNT"];
  }
  const trackId = tokens[1];
  if (!validId(trackId)) {
    return ["ERR ID"];
  }
  const style = parseStyle(tokens[2]);
  if (style === null) {
    return ["ERR STYLE"];
  }
  history.push(store);
  const result = harmonizeTrack(store, trackId, style);
  if (!commitOrRollback(history, result.err)) {
    return [result.err];
  }
  const values = [trackId, styleName(style), result.count, result.coverage, result.score];
  return ["HARMONY " + values.join(" ")];
}

function handleSet(tokens, store, history) {
  if (tokens.length !== 4) {
    return ["ERR ARG_COUNT"];
  }
  const trackId = tokens[1];
  if (!validId(trackId)) {
    return ["ERR ID"];
  }
  const field = parseField(tokens[2]);
  if (field === null) {
    return ["ERR FIELD"];
  }
  let value = null;
  let invalid = "ERR NUMBER";
  if (field === 2) {
    value = parseRoot(tokens[3]);
    invalid = "ERR ROOT";
  } else if (field === 3) {
    value = parseMode(tokens[3]);
    invalid = "ERR MODE";
  } else {
    value = parseInteger(tokens[3]);
  }
  if (value === null) {
    return [invalid];
  }
  history.push(store);
  const error = updateTrack(store, trackId, field, value);
  if (!commitOrRollback(history, error)) {
    return [error];
  }
  return ["SET " + trackId + " " + fieldName(field) + " " + normalizedSet(field, value)];
}

function handleDelete(tokens, store, history) {
  if (tokens.length !== 2) {
    return ["ERR ARG_COUNT"];
  }
  const trackId = tokens[1];
  if (!validId(trackId)) {
    return ["ERR ID"];
  }
  history.push(store);
  const error = deleteTrack(store, trackId);
  if (!commitOrRollback(history, error)) {
    return [error];
  }
  return ["DELETED " + trackId];
}

function handleList(tokens, store) {
  if (tokens.length === 1 || (tokens.length === 2 && tokens[1] === "ALL")) {
    return allTracks(store);
  }
  if (tokens.length < 2) {
    return ["ERR ARG_COUNT"];
  }
  const mode = tokens[1];
  if (mode === "STATS") {
    if (tokens.length !== 2) {
      return ["ERR ARG_COUNT"];
    }
    return [statsLine(store)];
  }
  if (mode === "TOP") {
    if (tokens.length !== 3) {
      return ["ERR ARG_COUNT"];
    }
    const limit = parseInteger(tokens[2]);
    if (limit === null) {
      return ["ERR NUMBER"];
    }
    if (limit <= 0) {
      return ["ERR VALUE"];
    }
    return rankingLines(store, limit);
  }
  if (mode === "FILTER") {
    if (tokens.length !== 3) {
      return ["ERR ARG_COUNT"];
    }
    const minimum = parseInteger(tokens[2]);
    if (minimum === null) {
      return ["ERR NUMBER"];
    }
    if (minimum < 0 || minimum > 100) {
      return ["ERR LEVEL"];
    }
    return filterTracks(store, minimum);
  }
  if (mode === "SHOW") {
    if (tokens.length !== 3) {
      return ["ERR ARG_COUNT"];
    }
    const trackId = tokens[2];
    if (!validId(trackId)) {
      return ["ERR ID"];
    }
    const lines = showTrack(store, trackId);
    if (lines === null) {
      return ["ERR NOT_FOUND"];
    }
    return lines;
  }
  if (tokens.length > 2) {
    return ["ERR ARG_COUNT"];
  }
  return ["ERR SUBCOMMAND"];
}

function execute(tokens, store, history) {
  const command = tokens[0];
  if (command === "ADD") {
    return handleAdd(tokens, store, history);
  }
  if (command === "NOTE") {
    return handleNote(tokens, store, history);
  }
  if (command === "HARMONIZE") {
    return handleHarmonize(tokens, store, history);
  }
  if (command === "SET") {
    return handleSet(tokens, store, history);
  }
  if (command === "DEL") {
    return handleDelete(tokens, store, history);
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR ARG_COUNT"];
    }
    const depth = history.undo(store);
    if (depth === null) {
      return ["ERR UNDO_EMPTY"];
    }
    return ["UNDONE " + depth];
  }
  if (command === "LIST") {
    return handleList(tokens, store);
  }
  return ["ERR UNKNOWN"];
}

function runStream(text) {
  const store = new Store();
  const history = new History();
  const lines = text.split("\n");
  const output = [];
  for (let index = 0; index < lines.length; index += 1) {
    const tokens = tokenize(lines[index]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const result = execute(tokens, store, history);
    for (let part = 0; part < result.length; part += 1) {
      output.push(result[part]);
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const output = runStream(text);
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();

module.exports = { execute, runStream, handleList };
