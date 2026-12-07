const MAX_DIM = 20;
const MAX_CELLS = 400;

class Store {
  constructor() {
    this.initialized = false;
    this.rows = 0;
    this.cols = 0;
    this.target = 0;
    this.cells = [];
    this.path = [];
  }

  reset(rows, cols, target) {
    this.initialized = true;
    this.rows = rows;
    this.cols = cols;
    this.target = target;
    this.cells = [];
    for (let r = 0; r < rows; r += 1) {
      const row = [];
      for (let c = 0; c < cols; c += 1) {
        row.push(0);
      }
      this.cells.push(row);
    }
    this.path = [];
  }

  inBounds(r, c) {
    if (!this.initialized) {
      return false;
    }
    return r >= 1 && r <= this.rows && c >= 1 && c <= this.cols;
  }

  get(r, c) {
    if (!this.inBounds(r, c)) {
      return 0;
    }
    return this.cells[r - 1][c - 1];
  }

  put(r, c, value) {
    if (!this.inBounds(r, c)) {
      return false;
    }
    this.cells[r - 1][c - 1] = value;
    return true;
  }

  pathContains(r, c) {
    for (let index = 0; index < this.path.length; index += 1) {
      const pos = this.path[index];
      if (pos.r === r && pos.c === c) {
        return true;
      }
    }
    return false;
  }

  pathLast() {
    if (this.path.length === 0) {
      return null;
    }
    return this.path[this.path.length - 1];
  }

  pushPath(r, c) {
    if (this.path.length >= MAX_CELLS) {
      return false;
    }
    this.path.push({ r, c });
    return true;
  }

  popPath() {
    if (this.path.length === 0) {
      return null;
    }
    return this.path.pop();
  }

  pathSum() {
    let total = 0;
    for (let index = 0; index < this.path.length; index += 1) {
      const pos = this.path[index];
      total += this.get(pos.r, pos.c);
    }
    return total;
  }

  clear() {
    this.initialized = false;
    this.rows = 0;
    this.cols = 0;
    this.target = 0;
    this.cells = [];
    this.path = [];
  }
}

module.exports = { Store, MAX_DIM, MAX_CELLS };
