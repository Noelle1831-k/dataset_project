const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function integer(text) {
  return parser.parseInteger(text);
}

function execute(game, tokens) {
  const command = tokens[0].toUpperCase();
  if (command === "INIT") {
    if (tokens.length !== 4) {
      return ["ERR SYNTAX"];
    }
    const values = [integer(tokens[1]), integer(tokens[2]), integer(tokens[3])];
    if (values.some((value) => value === null)) {
      return ["ERR SYNTAX"];
    }
    const gold = values[0];
    const hp = values[1];
    const capacity = values[2];
    if (gold < 0 || gold > 1000000000 || hp < 1 || hp > 1000000000 || capacity < 1 || capacity > 1000) {
      return ["ERR DOMAIN"];
    }
    store.resetGame(game, gold, hp, capacity);
    return ["OK INIT"];
  }
  if (command === "ADD") {
    if (tokens.length !== 5 || !parser.isIdentifier(tokens[1])) {
      return ["ERR SYNTAX"];
    }
    const values = [integer(tokens[2]), integer(tokens[3]), integer(tokens[4])];
    if (values.some((value) => value === null)) {
      return ["ERR SYNTAX"];
    }
    const depth = values[0];
    const threat = values[1];
    const reward = values[2];
    if (!parser.inRange(depth, 1, 100) || !parser.inRange(threat, 1, 1000) || !parser.inRange(reward, 0, 100000)) {
      return ["ERR DOMAIN"];
    }
    return [mutations.addRoom(game, tokens[1], depth, threat, reward)];
  }
  if (command === "UPDATE") {
    if (tokens.length !== 4 || !parser.isIdentifier(tokens[1])) {
      return ["ERR SYNTAX"];
    }
    const values = [integer(tokens[2]), integer(tokens[3])];
    if (values.some((value) => value === null)) {
      return ["ERR SYNTAX"];
    }
    const threat = values[0];
    const reward = values[1];
    if (!parser.inRange(threat, 1, 1000) || !parser.inRange(reward, 0, 100000)) {
      return ["ERR DOMAIN"];
    }
    return [mutations.updateRoom(game, tokens[1], threat, reward)];
  }
  if (command === "REMOVE") {
    if (tokens.length !== 2 || !parser.isIdentifier(tokens[1])) {
      return ["ERR SYNTAX"];
    }
    return [mutations.removeRoom(game, tokens[1])];
  }
  if (command === "DELVE") {
    if (tokens.length !== 3 || !parser.isIdentifier(tokens[1])) {
      return ["ERR SYNTAX"];
    }
    const power = integer(tokens[2]);
    if (power === null) {
      return ["ERR SYNTAX"];
    }
    if (power < 0 || power > 1000000000) {
      return ["ERR DOMAIN"];
    }
    return [mutations.delve(game, tokens[1], power)];
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR SYNTAX"];
    }
    return [history.undo(game)];
  }
  if (command === "QUERY") {
    return query.queryRooms(game, tokens.slice(1));
  }
  if (command === "RANK") {
    if (tokens.length !== 2) {
      return ["ERR SYNTAX"];
    }
    const limit = integer(tokens[1]);
    if (limit === null) {
      return ["ERR SYNTAX"];
    }
    return ranking.rankRooms(game, limit);
  }
  if (command === "STATS") {
    if (tokens.length !== 1) {
      return ["ERR SYNTAX"];
    }
    return [analytics.buildStats(game)];
  }
  return ["ERR SYNTAX"];
}

function main() {
  const game = store.newGame();
  const input = fs.readFileSync(0, "utf8");
  const sourceLines = input.split(/\r?\n/);
  const output = [];
  for (let i = 0; i < sourceLines.length; i += 1) {
    const tokens = parser.tokenize(sourceLines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    const produced = execute(game, tokens);
    for (let j = 0; j < produced.length; j += 1) {
      output.push(produced[j]);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();
