"use strict";

const parser = require("./parser");

function cmdQuery(st, args) {
  if (args.length < 1 || args.length > 2) {
    return "ERR BAD_ARGS";
  }
  const pid = parser.parsePid(args[0]);
  if (!st.validPid(pid)) {
    return "ERR BAD_PID";
  }
  if (st.nPlayers === 0) {
    return "ERR NO_INIT";
  }
  let wanted = null;
  if (args.length === 2) {
    const parsed = parser.parseTile(args[1]);
    if (parsed === null) {
      return "ERR BAD_TILE";
    }
    wanted = parsed[0];
  }
  let cells = st.cellsOf(pid);
  if (wanted !== null) {
    cells = cells.filter((cell) => cell[2] === wanted);
  }
  let body = "-";
  if (cells.length > 0) {
    const pieces = [];
    for (let i = 0; i < cells.length; i += 1) {
      pieces.push(String(cells[i][0]) + "," + String(cells[i][1]) + ":" + cells[i][2]);
    }
    body = pieces.join(";");
  }
  return "QUERY P" + String(pid) + " " + String(st.counts[pid]) + " "
    + String(st.scores[pid]) + " " + body;
}

function cmdState(st, args) {
  if (args.length !== 0) {
    return "ERR BAD_ARGS";
  }
  if (st.nPlayers === 0) {
    return "ERR NO_INIT";
  }
  const lines = [];
  for (let r = 0; r < parser.BOARD_SIZE; r += 1) {
    const row = st.grid[r].join("");
    lines.push("ROW " + String(r) + " " + row);
  }
  return lines.join("\n");
}

function scanComponent(st, r, c, visited) {
  const letter = st.cell(r, c);
  const stack = [[r, c]];
  visited[r][c] = true;
  const found = [];
  while (stack.length > 0) {
    const cur = stack.pop();
    found.push(cur);
    for (let d = 0; d < parser.DIRS.length; d += 1) {
      const nr = cur[0] + parser.DIRS[d][0];
      const nc = cur[1] + parser.DIRS[d][1];
      if (!st.inRange(nr, nc)) {
        continue;
      }
      if (visited[nr][nc]) {
        continue;
      }
      if (st.cell(nr, nc) !== letter) {
        continue;
      }
      visited[nr][nc] = true;
      stack.push([nr, nc]);
    }
  }
  return found;
}

module.exports = { cmdQuery, cmdState, scanComponent };
