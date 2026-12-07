"use strict";

const { in_range, need_argc, parse_int } = require("./parser");
const { coverage_bps, subject_mean } = require("./query");

function rank_entries(store) {
  const rows = [];
  for (let i = 0; i < store.order.length; i += 1) {
    const imageId = store.order[i];
    const image = store.images.get(imageId);
    const subj = image.subjectCount();
    const ratio = coverage_bps(subj, image.pixels.length);
    rows.push({ ratio, imageId, subj });
  }
  rows.sort((left, right) => {
    if (left.ratio !== right.ratio) {
      return right.ratio - left.ratio;
    }
    if (left.imageId < right.imageId) {
      return -1;
    }
    if (left.imageId > right.imageId) {
      return 1;
    }
    return 0;
  });
  return rows;
}

function cmd_top(store, history, args) {
  need_argc(args, 1);
  const limit = parse_int(args[0]);
  in_range(limit, 1, 100);
  const rows = rank_entries(store);
  const shown = limit < rows.length ? rows.slice(0, limit) : rows;
  const lines = ["TOP " + shown.length];
  let rank = 1;
  for (let i = 0; i < shown.length; i += 1) {
    const row = shown[i];
    lines.push(rank + " " + row.imageId + " " + row.ratio + " " + row.subj);
    rank += 1;
  }
  return lines;
}

function best_subject_mean(store) {
  const rows = rank_entries(store);
  if (rows.length === 0) {
    return 0;
  }
  return subject_mean(store.images.get(rows[0].imageId));
}

module.exports = { rank_entries, cmd_top, best_subject_mean };
