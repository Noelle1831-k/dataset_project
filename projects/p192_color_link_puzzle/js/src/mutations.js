const history = require("./history");
const parser = require("./parser");

function init_game(game, tokens) {
  if (!parser.has_args(tokens, 2)) {
    return parser.fail("ARGS");
  }
  const values = parser.parse_numbers(tokens, 2);
  if (values === null) {
    return parser.fail("ARG");
  }
  const rows = values[0];
  const cols = values[1];
  if (rows < 1 || rows > 10 || cols < 1 || cols > 10) {
    return parser.fail("RANGE");
  }
  game.reset(rows, cols);
  return "OK INIT " + rows + " " + cols;
}

function add_block(game, tokens) {
  if (!parser.has_args(tokens, 3)) {
    return parser.fail("ARGS");
  }
  const values = parser.parse_numbers(tokens, 3);
  if (values === null) {
    return parser.fail("ARG");
  }
  if (!game.initialized) {
    return parser.fail("NOSTATE");
  }
  const row = values[0];
  const col = values[1];
  const color = values[2];
  if (row < 1 || row > game.rows || col < 1 || col > game.cols) {
    return parser.fail("RANGE");
  }
  if (!parser.is_color(color)) {
    return parser.fail("COLOR");
  }
  if (game.get(row - 1, col - 1) !== 0) {
    return parser.fail("OCCUPIED");
  }
  history.record(game);
  game.set(row - 1, col - 1, color);
  game.adds += 1;
  return "OK ADD " + row + " " + col + " " + color;
}

function shortest_path(game, r1, c1, r2, c2) {
  const distance = [];
  for (let row = 0; row < game.rows; row += 1) {
    const line = [];
    for (let col = 0; col < game.cols; col += 1) {
      line.push(-1);
    }
    distance.push(line);
  }
  const steps = [[-1, 0], [1, 0], [0, -1], [0, 1]];
  const queue = [[r1, c1]];
  let head = 0;
  distance[r1][c1] = 0;
  while (head < queue.length) {
    const current = queue[head];
    head += 1;
    const row = current[0];
    const col = current[1];
    if (row === r2 && col === c2) {
      return distance[row][col];
    }
    for (let i = 0; i < steps.length; i += 1) {
      const nr = row + steps[i][0];
      const nc = col + steps[i][1];
      if (!game.inside(nr, nc) || distance[nr][nc] !== -1) {
        continue;
      }
      if (game.board[nr][nc] !== 0 && !(nr === r2 && nc === c2)) {
        continue;
      }
      distance[nr][nc] = distance[row][col] + 1;
      queue.push([nr, nc]);
    }
  }
  return 0;
}

function link_blocks(game, tokens) {
  if (!parser.has_args(tokens, 4)) {
    return parser.fail("ARGS");
  }
  const values = parser.parse_numbers(tokens, 4);
  if (values === null) {
    return parser.fail("ARG");
  }
  if (!game.initialized) {
    return parser.fail("NOSTATE");
  }
  const r1 = values[0];
  const c1 = values[1];
  const r2 = values[2];
  const c2 = values[3];
  if (r1 < 1 || r1 > game.rows || c1 < 1 || c1 > game.cols) {
    return parser.fail("RANGE");
  }
  if (r2 < 1 || r2 > game.rows || c2 < 1 || c2 > game.cols) {
    return parser.fail("RANGE");
  }
  if (r1 === r2 && c1 === c2) {
    return parser.fail("SAME");
  }
  const a = game.get(r1 - 1, c1 - 1);
  const b = game.get(r2 - 1, c2 - 1);
  if (a === 0 || b === 0) {
    return parser.fail("EMPTY");
  }
  if (a !== b) {
    return parser.fail("COLOR");
  }
  const path_steps = shortest_path(game, r1 - 1, c1 - 1, r2 - 1, c2 - 1);
  if (path_steps === 0) {
    return parser.fail("NO_PATH");
  }
  history.record(game);
  const gain = 100 + 5 * a + 10 * (path_steps - 1);
  game.score += gain;
  game.moves += 1;
  game.links += 1;
  game.set(r1 - 1, c1 - 1, 0);
  game.set(r2 - 1, c2 - 1, 0);
  return "OK LINK " + r1 + " " + c1 + " " + r2 + " " + c2 + " " +
    a + " " + path_steps + " " + gain + " " + game.score;
}

module.exports = { init_game, add_block, shortest_path, link_blocks };
