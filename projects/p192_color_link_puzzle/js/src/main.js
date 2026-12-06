const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function dispatch(game, tokens) {
  const command = tokens[0].toUpperCase();
  if (command === "INIT") {
    return [mutations.init_game(game, tokens)];
  }
  if (command === "ADD") {
    return [mutations.add_block(game, tokens)];
  }
  if (command === "LINK") {
    return [mutations.link_blocks(game, tokens)];
  }
  if (command === "UNDO") {
    return [history.undo(game, tokens)];
  }
  if (command === "QUERY") {
    return [query.handle_query(game, tokens)];
  }
  if (command === "RANK") {
    return ranking.rank_links(game, tokens);
  }
  if (command === "STATS") {
    return analytics.handle_stats(game, tokens);
  }
  return [parser.fail("UNKNOWN")];
}

function run() {
  const game = store.create_game();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.tokenize(lines[i]);
    if (tokens === null) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    const output = dispatch(game, tokens);
    for (let j = 0; j < output.length; j += 1) {
      console.log(output[j]);
    }
  }
}

run();
