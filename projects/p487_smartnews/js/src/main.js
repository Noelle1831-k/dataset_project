"use strict";
const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

const CHANGING = {
  ADD: mutations.cmdAdd,
  DEL: mutations.cmdDel,
  PREF: mutations.cmdPref,
  TOUCH: mutations.cmdTouch,
  TICK: mutations.cmdTick,
};

function handleRecommend(catalog, args) {
  if (args.length !== 2) {
    return "ERR ARGS REC";
  }
  const [user, limitText] = args;
  if (!parser.isIdentifier(user)) {
    return "ERR ARG REC";
  }
  const limit = parser.parseInteger(limitText);
  if (limit === null) {
    return "ERR ARG REC";
  }
  if (limit < 1 || limit > 50) {
    return "ERR RANGE k";
  }
  return ranking.recommend(catalog, user, limit);
}

function handleList(catalog, args) {
  if (args.length !== 1) {
    return "ERR ARGS LIST";
  }
  const topic = args[0];
  if (!parser.isIdentifier(topic)) {
    return "ERR ARG LIST";
  }
  return query.listTopic(catalog, topic);
}

function dispatch(catalog, hist, tokens) {
  const command = parser.commandOf(tokens);
  const args = tokens.slice(1);
  if (Object.prototype.hasOwnProperty.call(CHANGING, command)) {
    const handler = CHANGING[command];
    history.begin(hist, catalog, command);
    const text = handler(catalog, args);
    if (!text.startsWith("OK ")) {
      history.abort(hist);
    }
    return text;
  }
  if (command === "REC") {
    return handleRecommend(catalog, args);
  }
  if (command === "LIST") {
    return handleList(catalog, args);
  }
  if (command === "STATS") {
    if (args.length !== 0) {
      return "ERR ARGS STATS";
    }
    return analytics.formatStats(catalog);
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      return "ERR ARGS UNDO";
    }
    return history.undo(hist, catalog);
  }
  if (command === "QUIT") {
    return null;
  }
  return "ERR CMD " + command;
}

function run(text, write) {
  const catalog = store.newStore();
  const hist = history.newHistory();
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    const result = dispatch(catalog, hist, tokens);
    if (result === null) {
      break;
    }
    write(result);
  }
}

function main() {
  let input = "";
  try {
    input = fs.readFileSync(0, "utf8");
  } catch (err) {
    input = "";
  }
  run(input, (line) => {
    process.stdout.write(line + "\n");
  });
  return 0;
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { dispatch, run, main };
