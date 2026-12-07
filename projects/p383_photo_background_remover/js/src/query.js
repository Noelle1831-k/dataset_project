"use strict";

const { need_argc, need_id } = require("./parser");
const { bbox_of } = require("./store");

function coverage_bps(subject, pixels) {
  if (pixels <= 0) {
    return 0;
  }
  return Math.floor((subject * 10000) / pixels);
}

function subject_mean(image) {
  let total = 0;
  let count = 0;
  for (let i = 0; i < image.pixels.length; i += 1) {
    if (image.mask[i] === 0) {
      total += image.pixels[i];
      count += 1;
    }
  }
  if (count === 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function bbox_text(image) {
  const box = bbox_of(image);
  if (box === null) {
    return "-";
  }
  return box[0] + "," + box[1] + "," + box[2] + "," + box[3];
}

function cmd_query(store, history, args) {
  need_argc(args, 1);
  const imageId = need_id(args[0]);
  const image = store.lookup(imageId);
  const subj = image.subjectCount();
  const pixels = image.pixels.length;
  const bg = pixels - subj;
  const ratio = coverage_bps(subj, pixels);
  const mean = subject_mean(image);
  return ["IMG " + imageId + " " + image.width + " " + image.height + " " + subj +
    " " + bg + " " + ratio + " " + mean + " " + bbox_text(image)];
}

module.exports = { coverage_bps, subject_mean, bbox_text, cmd_query };
