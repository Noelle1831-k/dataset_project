"use strict";

const fs = require("fs");
const { Stats, analyzePassword } = require("./analytics");
const { History } = require("./history");
const {
  addProfile,
  deleteProfile,
  generatePasswords,
  updateProfile,
} = require("./mutations");
const {
  classesText,
  parseClasses,
  parseFlag,
  parseIntStrict,
  tokenize,
  validName,
  validPassword,
} = require("./parser");
const { filtered, formatItem } = require("./query");
const { capacity, ranked } = require("./ranking");
const { MAX_PROFILES, Store } = require("./store");

function handleAdd(store, history, tokens) {
  if (tokens.length !== 5) {
    console.log("ERR SYNTAX");
    return;
  }
  const name = tokens[1];
  const length = parseIntStrict(tokens[2]);
  const mask = parseClasses(tokens[3]);
  const flag = parseFlag(tokens[4]);
  if (!validName(name)) {
    console.log("ERR NAME");
  } else if (length === null || length < 4 || length > 128) {
    console.log("ERR LENGTH");
  } else if (mask === null) {
    console.log("ERR CLASSES");
  } else if (flag === null) {
    console.log("ERR FLAG");
  } else {
    const error = addProfile(store, history, name, length, mask, flag);
    console.log(error !== null ? error : "OK ADD " + name);
  }
}

function handleUpdate(store, history, tokens) {
  if (tokens.length !== 5) {
    console.log("ERR SYNTAX");
    return;
  }
  const name = tokens[1];
  const length = parseIntStrict(tokens[2]);
  const mask = parseClasses(tokens[3]);
  const flag = parseFlag(tokens[4]);
  if (!validName(name)) {
    console.log("ERR NAME");
  } else if (length === null || length < 4 || length > 128) {
    console.log("ERR LENGTH");
  } else if (mask === null) {
    console.log("ERR CLASSES");
  } else if (flag === null) {
    console.log("ERR FLAG");
  } else {
    const error = updateProfile(store, history, name, length, mask, flag);
    console.log(error !== null ? error : "OK UPDATE " + name);
  }
}

function handleGenerate(store, tokens, stats) {
  if (tokens.length !== 3) {
    console.log("ERR SYNTAX");
    return;
  }
  const name = tokens[1];
  const count = parseIntStrict(tokens[2]);
  if (!validName(name)) {
    console.log("ERR NAME");
    return;
  }
  if (count === null || count < 1 || count > 50) {
    console.log("ERR COUNT");
    return;
  }
  const result = generatePasswords(store, name, count, stats);
  if (result.error !== null) {
    console.log(result.error);
    return;
  }
  for (const password of result.passwords) {
    console.log("PASS " + name + " " + password);
  }
  console.log("OK GEN " + name + " " + count);
}

function handleList(store, tokens) {
  if (tokens.length > 2) {
    console.log("ERR SYNTAX");
    return;
  }
  const mode = tokens.length === 1 ? "all" : tokens[1];
  if (!["all", "u", "l", "d", "s", "clean"].includes(mode)) {
    console.log("ERR ARG");
    return;
  }
  const items = filtered(store, mode);
  for (const profile of items) {
    console.log(formatItem(profile));
  }
  console.log("OK LIST " + items.length);
}

function handleRank(store, tokens) {
  if (tokens.length !== 2) {
    console.log("ERR SYNTAX");
    return;
  }
  const limit = parseIntStrict(tokens[1]);
  if (limit === null || limit < 1 || limit > MAX_PROFILES) {
    console.log("ERR COUNT");
    return;
  }
  const items = ranked(store, limit);
  let position = 1;
  for (const profile of items) {
    console.log("RANK " + position + " " + profile.name + " " + capacity(profile));
    position += 1;
  }
  console.log("OK RANK " + items.length);
}

function handleStats(store, stats, tokens) {
  if (tokens.length !== 1) {
    console.log("ERR SYNTAX");
    return;
  }
  const values = stats.summary(store.profiles.length);
  console.log(
    "STATS profiles=" + values[0] + " generated=" + values[1] +
    " mean_len=" + values[2] + " median_len=" + values[3] +
    " min_score=" + values[4] + " max_score=" + values[5]
  );
}

function handleUndo(store, history, tokens) {
  if (tokens.length !== 1) {
    console.log("ERR SYNTAX");
    return;
  }
  const snapshot = history.undo(store);
  if (snapshot === null) {
    console.log("ERR EMPTY");
  } else {
    console.log("UNDO " + snapshot.action + " " + snapshot.name);
  }
}

function dispatch(store, history, stats, line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return true;
  }
  const command = tokens[0];
  if (command === "QUIT") {
    if (tokens.length !== 1) {
      console.log("ERR SYNTAX");
      return true;
    }
    return false;
  }
  if (command === "SEED") {
    if (tokens.length !== 2) {
      console.log("ERR SYNTAX");
    } else {
      const seed = parseIntStrict(tokens[1]);
      if (seed === null || seed < 1 || seed > 2147483647) {
        console.log("ERR SEED");
      } else {
        store.resetSeed(seed);
        console.log("OK SEED " + seed);
      }
    }
  } else if (command === "ADD") {
    handleAdd(store, history, tokens);
  } else if (command === "UPDATE") {
    handleUpdate(store, history, tokens);
  } else if (command === "DEL") {
    if (tokens.length !== 2) {
      console.log("ERR SYNTAX");
    } else if (!validName(tokens[1])) {
      console.log("ERR NAME");
    } else {
      const error = deleteProfile(store, history, tokens[1]);
      console.log(error !== null ? error : "OK DEL " + tokens[1]);
    }
  } else if (command === "GEN") {
    handleGenerate(store, tokens, stats);
  } else if (command === "CHECK") {
    if (tokens.length !== 2) {
      console.log("ERR SYNTAX");
    } else if (!validPassword(tokens[1])) {
      console.log("ERR PASSWORD");
    } else {
      const info = analyzePassword(tokens[1]);
      console.log(
        "CHECK " + info.score + " " + info.classes + " " + info.unique +
        " " + info.ambiguous
      );
    }
  } else if (command === "LIST") {
    handleList(store, tokens);
  } else if (command === "RANK") {
    handleRank(store, tokens);
  } else if (command === "STATS") {
    handleStats(store, stats, tokens);
  } else if (command === "UNDO") {
    handleUndo(store, history, tokens);
  } else {
    console.log("ERR UNKNOWN");
  }
  return true;
}

function main() {
  const raw = fs.readFileSync(0, "utf8");
  const lines = raw.split(/\n/);
  const store = new Store();
  const history = new History();
  const stats = new Stats();
  for (const line of lines) {
    if (!dispatch(store, history, stats, line)) {
      break;
    }
  }
}

main();
