"use strict";

function buildGrid(rows, cols, level, colors) {
    const grid = [];
    for (let r = 0; r < rows; r += 1) {
        const row = [];
        for (let c = 0; c < cols; c += 1) {
            row.push(((Math.floor(r / 2) * 3 + Math.floor(c / 2) * 5 + level) % colors) + 1);
        }
        grid.push(row);
    }
    return grid;
}

function createBoard(rows, cols, level, colors) {
    return {
        rows, cols, level, colors,
        grid: buildGrid(rows, cols, level, colors),
        moves: 6 + level * 2,
        score: 0,
        combo: 0,
        prevColor: 0,
        cleared: 0,
        target: level * 220,
    };
}

function cloneBoard(board) {
    return Object.assign({}, board, { grid: board.grid.map((row) => row.slice()) });
}

function inBounds(board, row, col) {
    return row >= 0 && row < board.rows && col >= 0 && col < board.cols;
}

function colorAt(board, row, col) {
    return inBounds(board, row, col) ? board.grid[row][col] : 0;
}

function clearComponent(board, row, col) {
    const color = board.grid[row][col];
    const stack = [[row, col]];
    const seen = new Set([row + "," + col]);
    while (stack.length > 0) {
        const [curR, curC] = stack.pop();
        board.grid[curR][curC] = 0;
        for (const [dr, dc] of [[1, 0], [-1, 0], [0, 1], [0, -1]]) {
            const nr = curR + dr;
            const nc = curC + dc;
            const key = nr + "," + nc;
            if (seen.has(key) || !inBounds(board, nr, nc)) continue;
            if (board.grid[nr][nc] === color) {
                seen.add(key);
                stack.push([nr, nc]);
            }
        }
    }
    return seen.size;
}

function emptyCount(board) {
    let total = 0;
    for (const row of board.grid) {
        for (const value of row) {
            if (value === 0) total += 1;
        }
    }
    return total;
}

function createLink(seq, color, size, score, combo) {
    return { seq, id: "C" + seq, color, size, score, combo };
}

module.exports = { createBoard, cloneBoard, inBounds, colorAt, clearComponent, emptyCount, createLink };
