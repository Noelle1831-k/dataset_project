"use strict";

const { need_argc } = require("./parser");

function global_mean(store) {
  let total = 0;
  let count = 0;
  for (let i = 0; i < store.order.length; i += 1) {
    const image = store.images.get(store.order[i]);
    for (let j = 0; j < image.pixels.length; j += 1) {
      total += image.pixels[j];
      count += 1;
    }
  }
  if (count === 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function totals(store) {
  let pixels = 0;
  let subject = 0;
  for (let i = 0; i < store.order.length; i += 1) {
    const image = store.images.get(store.order[i]);
    pixels += image.pixels.length;
    subject += image.subjectCount();
  }
  const background = pixels - subject;
  return { pixels, subject, background };
}

function cmd_stats(store, history, args) {
  need_argc(args, 0);
  const sums = totals(store);
  const mean = global_mean(store);
  return ["STATS images=" + store.count() + " pixels=" + sums.pixels +
    " subject=" + sums.subject + " background=" + sums.background + " mean=" + mean];
}

module.exports = { global_mean, totals, cmd_stats };
