"use strict";

const { MAX_ANCHORS, MAX_COLOR, MAX_PATH } = require("./parser");

class Store {
  constructor() {
    this.rows = 0;
    this.cols = 0;
    this.inited = false;
    this.cells = [];
    this.anchors = [];
    this.links = [];
    this.history = [];
  }

  reset(rows, cols) {
    this.rows = rows;
    this.cols = cols;
    this.inited = true;
    this.cells = new Array(rows * cols).fill(0);
    this.anchors = [];
    this.links = new Array(MAX_COLOR + 1).fill(null);
    this.history = [];
  }

  index(r, c) {
    return (r - 1) * this.cols + (c - 1);
  }

  get(r, c) {
    return this.cells[this.index(r, c)];
  }

  put(r, c, color) {
    this.cells[this.index(r, c)] = color;
  }

  anchor_count(color) {
    let total = 0;
    for (const entry of this.anchors) {
      if (entry[0] === color) {
        total += 1;
      }
    }
    return total;
  }

  add_anchor(color, r, c) {
    if (this.anchors.length >= MAX_ANCHORS) {
      return false;
    }
    if (this.anchor_count(color) >= 2) {
      return false;
    }
    this.anchors.push([color, r, c]);
    return true;
  }

  remove_anchor(color, r, c) {
    for (let i = 0; i < this.anchors.length; i += 1) {
      const entry = this.anchors[i];
      if (entry[0] === color && entry[1] === r && entry[2] === c) {
        this.anchors.splice(i, 1);
        return true;
      }
    }
    return false;
  }

  anchors_of(color) {
    const out = [];
    for (const entry of this.anchors) {
      if (entry[0] === color) {
        out.push([entry[1], entry[2]]);
      }
    }
    return out;
  }

  has_link(color) {
    return this.links[color] !== null;
  }

  set_link(color, cells) {
    this.links[color] = cells.slice();
  }

  clear_link(color) {
    this.links[color] = null;
  }

  link_len(color) {
    if (this.links[color] === null) {
      return 0;
    }
    return this.links[color].length;
  }

  covered() {
    let total = 0;
    for (const value of this.cells) {
      if (value !== 0) {
        total += 1;
      }
    }
    return total;
  }

  color_cells(color) {
    const out = [];
    for (let r = 1; r <= this.rows; r += 1) {
      for (let c = 1; c <= this.cols; c += 1) {
        if (this.get(r, c) === color) {
          out.push([r, c]);
        }
      }
    }
    return out;
  }

  push_history(entry) {
    if (this.history.length >= MAX_PATH) {
      this.history.shift();
    }
    this.history.push(entry);
  }

  pop_history() {
    if (this.history.length === 0) {
      return null;
    }
    return this.history.pop();
  }
}

module.exports = { Store };
