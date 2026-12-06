const parser = require("./parser");

function query_cell(game, tokens) {
  if (tokens.length !== 4) {
    return parser.fail("ARGS");
  }
  const row = parser.parse_int(tokens[2]);
  const col = parser.parse_int(tokens[3]);
  if (row === null || col === null) {
    return parser.fail("ARG");
  }
  if (row < 1 || row > game.rows || col < 1 || col > game.cols) {
    return parser.fail("RANGE");
  }
  const value = game.get(row - 1, col - 1);
  const shown = value === 0 ? "." : String(value);
  return "CELL " + row + " " + col + " " + shown;
}

function query_color(game, tokens) {
  if (tokens.length !== 3) {
    return parser.fail("ARGS");
  }
  const value = parser.parse_int(tokens[2]);
  if (value === null) {
    return parser.fail("ARG");
  }
  if (!parser.is_color(value)) {
    return parser.fail("COLOR");
  }
  const counts = game.colorCounts();
  return "COLOR " + value + " " + (counts[value] || 0);
}

function handle_query(game, tokens) {
  if (!game.initialized) {
    return parser.fail("NOSTATE");
  }
  if (tokens.length < 2) {
    return parser.fail("ARGS");
  }
  const sub = tokens[1].toUpperCase();
  if (sub === "CELL") {
    return query_cell(game, tokens);
  }
  if (sub === "COLOR") {
    return query_color(game, tokens);
  }
  if (sub === "FREE") {
    if (tokens.length !== 2) {
      return parser.fail("ARGS");
    }
    return "FREE " + game.empty();
  }
  return parser.fail("ARGS");
}

module.exports = { query_cell, query_color, handle_query };
