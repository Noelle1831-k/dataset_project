"use strict";

function createRegistry(state) {
  return {
    state,
    cell(x, y) {
      return state.board[y][x];
    },
    countColor(color) {
      let total = 0;
      for (const row of state.board) {
        for (const value of row) if (value === color) total += 1;
      }
      return total;
    },
    cells() {
      return state.width * state.height;
    },
    basisPoints(count) {
      const total = state.width * state.height;
      return total === 0 ? 0 : Math.floor(count * 10000 / total);
    },
    clearedCount(color) {
      return state.cleared[color] || 0;
    },
    rows() {
      const result = [];
      for (let index = 0; index < state.board.length; index += 1) {
        result.push([index, state.board[index].slice()]);
      }
      return result;
    },
    palette() {
      const colors = [];
      for (let color = 1; color <= state.colors; color += 1) colors.push(color);
      return colors;
    },
  };
}

module.exports = { createRegistry };
