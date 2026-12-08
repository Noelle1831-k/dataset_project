"use strict";

const { metricValue } = require("./metrics");

const METRICS = ["mean", "min", "max", "checksum"];
const ORDERS = ["asc", "desc"];

function inWidthRange(image, minWidth, maxWidth) {
  return image.w >= minWidth && image.w <= maxWidth;
}

function filterImages(images, minWidth, maxWidth) {
  return images.filter((image) => inWidthRange(image, minWidth, maxWidth));
}

function rankImages(images, metric, order, top, minWidth, maxWidth) {
  const candidates = filterImages(images, minWidth, maxWidth);
  candidates.sort((left, right) => {
    const leftValue = metricValue(left, metric);
    const rightValue = metricValue(right, metric);
    if (leftValue !== rightValue) {
      return order === "desc" ? rightValue - leftValue : leftValue - rightValue;
    }
    return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
  });
  return candidates.slice(0, top);
}

function formatRows(images, metric) {
  return images.map((image, index) =>
    `ROW ${index + 1} ${image.id} ${metricValue(image, metric)}`);
}

module.exports = { METRICS, ORDERS, filterImages, rankImages, formatRows };
