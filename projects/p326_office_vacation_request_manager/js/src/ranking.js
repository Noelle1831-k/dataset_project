"use strict";

const parser = require("./parser");

class Score {
  constructor(emp) {
    this.emp = emp;
    this.days = 0;
    this.count = 0;
    this.priority_sum = 0;
  }
}

function collect_scores(store, kind_filter) {
  const scores = [];
  for (let i = 0; i < store.employees.length; i += 1) {
    scores.push(new Score(store.employees[i].emp));
  }
  for (let i = 0; i < store.requests.length; i += 1) {
    const row = store.requests[i];
    if (row.status !== "APPROVED") {
      continue;
    }
    if (kind_filter !== null && row.kind !== kind_filter) {
      continue;
    }
    let found = null;
    for (let j = 0; j < scores.length; j += 1) {
      if (scores[j].emp === row.emp) {
        found = scores[j];
        break;
      }
    }
    if (found === null) {
      found = new Score(row.emp);
      scores.push(found);
    }
    found.days += row.days;
    found.count += 1;
    found.priority_sum += row.priority;
  }
  return scores;
}

function compare(left, right) {
  if (left.days !== right.days) {
    return left.days > right.days;
  }
  if (left.count !== right.count) {
    return left.count > right.count;
  }
  if (left.priority_sum !== right.priority_sum) {
    return left.priority_sum > right.priority_sum;
  }
  return left.emp < right.emp;
}

function sort_scores(scores) {
  for (let pos = 1; pos < scores.length; pos += 1) {
    const item = scores[pos];
    let scan = pos - 1;
    while (scan >= 0 && compare(item, scores[scan])) {
      scores[scan + 1] = scores[scan];
      scan -= 1;
    }
    scores[scan + 1] = item;
  }
  return scores;
}

function cmd_top(store, tokens) {
  if (tokens.length < 2 || tokens.length > 3) {
    return ["ERR SYNTAX"];
  }
  const want = parser.parse_int(tokens[1], 1, 100);
  if (want === null) {
    return ["ERR ARG"];
  }
  let kind_filter = null;
  if (tokens.length === 3) {
    kind_filter = parser.parse_filter(tokens[2], parser.KINDS);
    if (kind_filter === false) {
      return ["ERR ARG"];
    }
  }
  const scores = collect_scores(store, kind_filter);
  const active = [];
  for (let i = 0; i < scores.length; i += 1) {
    if (scores[i].count > 0) {
      active.push(scores[i]);
    }
  }
  sort_scores(active);
  let shown = want;
  if (shown > active.length) {
    shown = active.length;
  }
  const lines = ["TOP " + shown];
  for (let pos = 0; pos < shown; pos += 1) {
    const score = active[pos];
    lines.push("RANK " + (pos + 1) + " " + score.emp + " " + score.days + " " + score.count);
  }
  return lines;
}

module.exports = { Score, collect_scores, compare, sort_scores, cmd_top };
