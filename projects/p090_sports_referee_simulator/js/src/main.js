"use strict";

const fs = require("fs");
const { splitTokens, upperWord, validName } = require("./parser");
const { newMatch, sportIndex } = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function initCommand(tokens, match) {
  if (tokens.length !== 4) {
    return ["ERR ARGS"];
  }
  const sport = sportIndex(upperWord(tokens[1]));
  if (sport < 0) {
    return ["ERR SPORT"];
  }
  const home = tokens[2];
  const away = tokens[3];
  if (!validName(home) || !validName(away) || home === away) {
    return ["ERR TEAM"];
  }
  if (match.init) {
    return ["ERR REINIT"];
  }
  match.init = true;
  match.sport = sport;
  match.teams = [home, away];
  return ["OK INIT " + upperWord(tokens[1]) + " " + home + " " + away];
}

function dispatch(tokens, match, stack) {
  const cmd = upperWord(tokens[0]);
  if (cmd === "INIT") {
    return initCommand(tokens, match);
  }
  if (cmd === "SCORE" || cmd === "FOUL") {
    if (!match.init) {
      return ["ERR NOINIT"];
    }
    if (tokens.length !== 4) {
      return ["ERR ARGS"];
    }
    let result;
    if (cmd === "SCORE") {
      result = mutations.doScore(match, tokens[1], tokens[2], tokens[3]);
    } else {
      result = mutations.doFoul(match, tokens[1], tokens[2], tokens[3]);
    }
    if (result.record !== null) {
      history.push(stack, result.record);
    }
    return result.lines;
  }
  if (cmd === "UNDO") {
    if (!match.init) {
      return ["ERR NOINIT"];
    }
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    return history.undo(match, stack);
  }
  if (cmd === "STATE") {
    if (!match.init) {
      return ["ERR NOINIT"];
    }
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    return query.stateLines(match, history.depth(stack));
  }
  if (cmd === "TEAM") {
    if (!match.init) {
      return ["ERR NOINIT"];
    }
    if (tokens.length !== 2) {
      return ["ERR ARGS"];
    }
    return query.teamLines(match, tokens[1]);
  }
  if (cmd === "RANK") {
    if (!match.init) {
      return ["ERR NOINIT"];
    }
    if (tokens.length > 2) {
      return ["ERR ARGS"];
    }
    const text = tokens.length === 2 ? tokens[1] : "5";
    return ranking.rankLines(match, text);
  }
  if (cmd === "STATS") {
    if (!match.init) {
      return ["ERR NOINIT"];
    }
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    return analytics.statsLines(match);
  }
  return ["ERR CMD"];
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const rows = data.split("\n");
  const match = newMatch();
  const stack = [];
  const output = [];
  for (const row of rows) {
    const tokens = splitTokens(row);
    if (tokens.length === 0) {
      continue;
    }
    if (upperWord(tokens[0]) === "QUIT") {
      break;
    }
    for (const line of dispatch(tokens, match, stack)) {
      output.push(line);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

main();
