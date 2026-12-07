const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const { tokenize, argNumbers, error, ok } = require("./parser");
const { createGame } = require("./store");

const COMMANDS = ["INIT", "RECRUIT", "DEVELOP", "ATTACK", "MOVE", "UNDO", "STEP",
  "STATE", "QUERY", "RANK", "STATS", "SCORE", "QUIT"];

function doInit(tokens) {
  const parsed = argNumbers(tokens, 2);
  if (parsed.values === null) {
    return { game: null, line: error(parsed.code) };
  }
  const count = parsed.values[0];
  const gold = parsed.values[1];
  if (count < 1 || count > 64) {
    return { game: null, line: error("BAD_TERRITORY") };
  }
  if (gold < 0 || gold > 1000000) {
    return { game: null, line: error("BAD_GOLD") };
  }
  const game = createGame(count, gold);
  history.clear(game);
  return { game, line: ok("INIT", count, gold) };
}

function argCount(name) {
  if (name === "RECRUIT") {
    return 2;
  }
  if (name === "ATTACK" || name === "MOVE") {
    return 3;
  }
  return 1;
}

function dispatch(game, tokens) {
  const name = tokens[0];
  if (!COMMANDS.includes(name)) {
    return "ERR BAD_COMMAND";
  }
  if (name === "INIT") {
    return doInit(tokens).line;
  }
  if (name === "STEP" || name === "UNDO" || name === "STATS" || name === "SCORE") {
    if (tokens.length !== 1) {
      return error("BAD_ARGC");
    }
    if (name === "STEP") {
      return mutations.step(game);
    }
    if (name === "UNDO") {
      const undone = history.undo(game);
      return undone === null ? error("NOTHING_TO_UNDO") : ok("UNDO", undone);
    }
    if (name === "STATS") {
      return analytics.statsText(game);
    }
    return analytics.reportLine(game);
  }
  const parsed = argNumbers(tokens, argCount(name));
  if (parsed.values === null) {
    return error(parsed.code);
  }
  const values = parsed.values;
  if (name === "RECRUIT") {
    return mutations.recruit(game, values[0], values[1]);
  }
  if (name === "DEVELOP") {
    return mutations.develop(game, values[0]);
  }
  if (name === "MOVE") {
    return mutations.move(game, values[0], values[1], values[2]);
  }
  if (name === "ATTACK") {
    return mutations.attack(game, values[0], values[1], values[2]);
  }
  if (name === "STATE") {
    return query.stateText(game, values[0]);
  }
  if (name === "QUERY") {
    return query.ownerLines(game, values[0]).join("\n");
  }
  return ranking.rankLines(game, values[0]).join("\n");
}

function run(text) {
  const output = [];
  let game = null;
  for (const raw of text.split("\n")) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    const name = tokens[0];
    if (name === "QUIT") {
      break;
    }
    if (game === null && name !== "INIT") {
      output.push(error("NO_INIT"));
      continue;
    }
    if (name === "INIT") {
      const result = doInit(tokens);
      if (result.game !== null) {
        game = result.game;
      }
      output.push(result.line);
      continue;
    }
    output.push(dispatch(game, tokens));
  }
  return output;
}

const output = run(fs.readFileSync(0, "utf8"));
if (output.length > 0) {
  process.stdout.write(output.join("\n") + "\n");
}
