"use strict";

function markMatches(board, w, h) {
  const marks = new Array(w * h).fill(false);
  for (let r = 0; r < h; r += 1) {
    let c = 0;
    while (c < w) {
      const value = board[r * w + c];
      let end = c + 1;
      while (end < w && board[r * w + end] === value) {
        end += 1;
      }
      if (value >= 0 && end - c >= 3) {
        for (let k = c; k < end; k += 1) {
          marks[r * w + k] = true;
        }
      }
      c = end;
    }
  }
  for (let c = 0; c < w; c += 1) {
    let r = 0;
    while (r < h) {
      const value = board[r * w + c];
      let end = r + 1;
      while (end < h && board[end * w + c] === value) {
        end += 1;
      }
      if (value >= 0 && end - r >= 3) {
        for (let k = r; k < end; k += 1) {
          marks[k * w + c] = true;
        }
      }
      r = end;
    }
  }
  const result = [];
  for (let i = 0; i < marks.length; i += 1) {
    if (marks[i]) {
      result.push(i);
    }
  }
  return result;
}

function countMatches(board, w, h) {
  return markMatches(board, w, h).length;
}

function availableSwaps(game) {
  const candidates = [];
  const directions = [[0, 1], [1, 0]];
  for (let r = 0; r < game.h; r += 1) {
    for (let c = 0; c < game.w; c += 1) {
      for (let d = 0; d < directions.length; d += 1) {
        const nr = r + directions[d][0];
        const nc = c + directions[d][1];
        if (nr >= game.h || nc >= game.w) {
          continue;
        }
        if (game.get(r, c) === game.get(nr, nc)) {
          continue;
        }
        const trial = game.board.slice();
        const a = r * game.w + c;
        const b = nr * game.w + nc;
        const temp = trial[a];
        trial[a] = trial[b];
        trial[b] = temp;
        const matched = countMatches(trial, game.w, game.h);
        if (matched > 0) {
          candidates.push({ r1: r, c1: c, r2: nr, c2: nc, matches: matched });
        }
      }
    }
  }
  return candidates;
}

module.exports = { markMatches, countMatches, availableSwaps };
