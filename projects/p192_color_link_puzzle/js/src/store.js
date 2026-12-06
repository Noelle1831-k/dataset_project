class Game {
  constructor() {
    this.rows = 0;
    this.cols = 0;
    this.initialized = false;
    this.board = [];
    this.score = 0;
    this.moves = 0;
    this.adds = 0;
    this.links = 0;
    this.history = [];
  }

  reset(rows, cols) {
    this.rows = rows;
    this.cols = cols;
    this.initialized = true;
    this.board = [];
    for (let row = 0; row < rows; row += 1) {
      const line = [];
      for (let col = 0; col < cols; col += 1) {
        line.push(0);
      }
      this.board.push(line);
    }
    this.score = 0;
    this.moves = 0;
    this.adds = 0;
    this.links = 0;
    this.history = [];
  }

  inside(row, col) {
    return row >= 0 && row < this.rows && col >= 0 && col < this.cols;
  }

  get(row, col) {
    if (!this.inside(row, col)) {
      return null;
    }
    return this.board[row][col];
  }

  set(row, col, value) {
    if (this.inside(row, col)) {
      this.board[row][col] = value;
    }
  }

  filled() {
    let total = 0;
    for (let row = 0; row < this.rows; row += 1) {
      for (let col = 0; col < this.cols; col += 1) {
        if (this.board[row][col] !== 0) {
          total += 1;
        }
      }
    }
    return total;
  }

  empty() {
    return this.rows * this.cols - this.filled();
  }

  colorCounts() {
    const counts = {};
    for (let row = 0; row < this.rows; row += 1) {
      for (let col = 0; col < this.cols; col += 1) {
        const color = this.board[row][col];
        if (color !== 0) {
          counts[color] = (counts[color] || 0) + 1;
        }
      }
    }
    return counts;
  }
}

function create_game() {
  return new Game();
}

function make_snapshot(game) {
  return {
    rows: game.rows,
    cols: game.cols,
    initialized: game.initialized,
    board: game.board.map((line) => line.slice()),
    score: game.score,
    moves: game.moves,
    adds: game.adds,
    links: game.links,
  };
}

function restore_snapshot(game, snap) {
  game.rows = snap.rows;
  game.cols = snap.cols;
  game.initialized = snap.initialized;
  game.board = snap.board.map((line) => line.slice());
  game.score = snap.score;
  game.moves = snap.moves;
  game.adds = snap.adds;
  game.links = snap.links;
}

module.exports = { Game, create_game, make_snapshot, restore_snapshot };
