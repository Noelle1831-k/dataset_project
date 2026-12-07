"use strict";

const { Err, in_range, need_argc, need_id, parse_int } = require("./parser");
const { MAX_DIM, MAX_IMAGES, bbox_of, corners_tone } = require("./store");

function cmd_def(store, history, args) {
  need_argc(args, 4);
  const imageId = need_id(args[0]);
  const width = parse_int(args[1]);
  const height = parse_int(args[2]);
  const seed = parse_int(args[3]);
  in_range(width, 1, MAX_DIM);
  in_range(height, 1, MAX_DIM);
  in_range(seed, 0, 1000);
  if (store.images.has(imageId)) {
    throw new Err("EXISTS", imageId);
  }
  if (store.count() >= MAX_IMAGES) {
    throw new Err("RANGE");
  }
  history.push("DEF", imageId, null);
  const image = store.create(imageId, width, height, seed);
  return ["OK DEF " + image.imageId + " " + image.width + " " + image.height];
}

function cmd_bg(store, history, args) {
  need_argc(args, 2);
  const imageId = need_id(args[0]);
  const tolerance = parse_int(args[1]);
  in_range(tolerance, 0, 255);
  const image = store.lookup(imageId);
  history.push("BG", imageId, image.clone());
  const tone = corners_tone(image);
  image.bgTone = tone;
  let bgcount = 0;
  for (let i = 0; i < image.pixels.length; i += 1) {
    let diff = image.pixels[i] - tone;
    if (diff < 0) {
      diff = -diff;
    }
    if (diff <= tolerance) {
      image.mask[i] = 1;
      bgcount += 1;
    } else {
      image.mask[i] = 0;
    }
  }
  return ["OK BG " + imageId + " " + tone + " " + bgcount];
}

function cmd_select(store, history, args) {
  need_argc(args, 5);
  const imageId = need_id(args[0]);
  let x1 = parse_int(args[1]);
  let y1 = parse_int(args[2]);
  let x2 = parse_int(args[3]);
  let y2 = parse_int(args[4]);
  if (x1 > x2 || y1 > y2) {
    throw new Err("RANGE");
  }
  const image = store.lookup(imageId);
  if (x1 >= image.width || y1 >= image.height || x2 < 0 || y2 < 0) {
    throw new Err("RANGE");
  }
  if (x1 < 0) {
    x1 = 0;
  }
  if (y1 < 0) {
    y1 = 0;
  }
  if (x2 >= image.width) {
    x2 = image.width - 1;
  }
  if (y2 >= image.height) {
    y2 = image.height - 1;
  }
  history.push("SELECT", imageId, image.clone());
  for (let y = y1; y <= y2; y += 1) {
    for (let x = x1; x <= x2; x += 1) {
      image.mask[image.index(x, y)] = 0;
    }
  }
  const subj = image.subjectCount();
  return ["OK SELECT " + imageId + " " + x1 + " " + y1 + " " + x2 + " " + y2 + " " + subj];
}

function cmd_replace(store, history, args) {
  need_argc(args, 2);
  const imageId = need_id(args[0]);
  const color = parse_int(args[1]);
  in_range(color, -1, 255);
  const image = store.lookup(imageId);
  history.push("REPLACE", imageId, image.clone());
  image.replaceColor = color;
  return ["OK REPLACE " + imageId + " " + color];
}

function cmd_crop(store, history, args) {
  need_argc(args, 1);
  const imageId = need_id(args[0]);
  const image = store.lookup(imageId);
  const box = bbox_of(image);
  if (box === null) {
    throw new Err("EMPTY", imageId);
  }
  const [x1, y1, x2, y2] = box;
  const newW = x2 - x1 + 1;
  const newH = y2 - y1 + 1;
  history.push("CROP", imageId, image.clone());
  const pixels = [];
  const mask = [];
  for (let y = y1; y <= y2; y += 1) {
    for (let x = x1; x <= x2; x += 1) {
      const old = image.index(x, y);
      pixels.push(image.pixels[old]);
      mask.push(image.mask[old]);
    }
  }
  image.width = newW;
  image.height = newH;
  image.pixels = pixels;
  image.mask = mask;
  return ["OK CROP " + imageId + " " + x1 + " " + y1 + " " + x2 + " " + y2 + " " + newW + " " + newH];
}

module.exports = { cmd_def, cmd_bg, cmd_select, cmd_replace, cmd_crop };
