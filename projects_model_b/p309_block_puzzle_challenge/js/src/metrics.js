"use strict";

const { BOARD_SIZE, STATUSES } = require("./domain");
const { ensureKeys, parseIntStrict } = require("./lexer");
const { leaderboard } = require("./search");

function mean(values) {
  let total = 0;
  for (const value of values) total += value;
  return values.length > 0 ? Math.floor(total / values.length) : 0;
}

function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function p90(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const rank = Math.floor((9 * ordered.length + 9) / 10);
  return ordered[rank - 1];
}

function stats(registry, args) {
  ensureKeys(args, ["level", "limit"]);
  const level = parseIntStrict(args, "level", false, null, 1, 5);
  const limit = parseIntStrict(args, "limit", false, 3, 1, 10);
  const runs = registry.ordered().filter((run) => level === null || run.level === level);
  const scores = runs.map((run) => run.score);
  let moves = 0;
  let lines = 0;
  for (const run of runs) {
    moves += run.moves;
    lines += run.lines;
  }
  const counts = STATUSES.map((status) =>
    runs.filter((run) => run.status === status).length);
  const avg = mean(scores);
  let maximum = 0;
  for (const score of scores) maximum = Math.max(maximum, score);
  const output = [`STATS runs=${runs.length} active=${counts[0]} complete=${counts[1]} ` +
    `stuck=${counts[2]} abandoned=${counts[3]} moves=${moves} lines=${lines} ` +
    `mean=${avg} median=${median(scores)} p90=${p90(scores)} max=${maximum}`];
  const outliers = runs.filter((run) => run.score > avg * 2);
  outliers.sort((left, right) => left.id - right.id);
  outliers.sort((left, right) => right.score - left.score);
  for (const run of outliers) output.push(`OUTLIER id=${run.id} score=${run.score}`);
  const top = leaderboard(registry, level, limit);
  top.forEach((run, index) => {
    output.push(`TOP rank=${index + 1} id=${run.id} score=${run.score} ` +
      `lines=${run.lines} level=${run.level} status=${run.status}`);
  });
  output.push(`END top=${top.length}`);
  return output;
}

function renderState(run) {
  const output = [`RUN id=${run.id} level=${run.level} status=${run.status} ` +
    `score=${run.score} lines=${run.lines} moves=${run.moves} target=${run.target} ` +
    `combo=${run.combo}`];
  output.push(`HAND slot0=${run.hand[0]} slot1=${run.hand[1]} slot2=${run.hand[2]}`);
  let filled = 0;
  for (let row = 0; row < BOARD_SIZE; row += 1) {
    const cells = [];
    for (let col = 0; col < BOARD_SIZE; col += 1) {
      const value = run.board[row][col];
      if (value !== 0) filled += 1;
      cells.push(value !== 0 ? "#" : ".");
    }
    output.push(`ROW r=${row} data=${cells.join("")}`);
  }
  output.push(`END board=${BOARD_SIZE}x${BOARD_SIZE} filled=${filled} ` +
    `empty=${BOARD_SIZE * BOARD_SIZE - filled}`);
  return output;
}

module.exports = { mean, median, p90, stats, renderState };
