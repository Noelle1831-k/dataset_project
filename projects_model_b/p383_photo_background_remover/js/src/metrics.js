// Pure raster rollups and canonical INSPECT rendering.

const { TRANSPARENT } = require("./domain");

function subjectCount(photo) {
  let total = 0;
  for (const mask of photo.masks) {
    if (mask === 1) {
      total += 1;
    }
  }
  return total;
}

function removedCount(photo) {
  let total = 0;
  for (const color of photo.colors) {
    if (color === TRANSPARENT) {
      total += 1;
    }
  }
  return total;
}

function coverageBp(photo) {
  const pixels = photo.w * photo.h;
  if (pixels === 0) {
    return 0;
  }
  return Math.floor((subjectCount(photo) * 10000) / pixels);
}

function subjectColors(photo) {
  const values = [];
  for (let i = 0; i < photo.colors.length; i += 1) {
    if (photo.masks[i] === 1 && photo.colors[i] >= 0) {
      values.push(photo.colors[i]);
    }
  }
  values.sort((left, right) => left - right);
  return values;
}

function meanColor(photo) {
  const values = subjectColors(photo);
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function percentile(photo, pct) {
  const values = subjectColors(photo);
  if (values.length === 0) {
    return 0;
  }
  let index = Math.floor((values.length * pct) / 100);
  if (index >= values.length) {
    index = values.length - 1;
  }
  return values[index];
}

function boundingBox(photo) {
  let minX = photo.w;
  let minY = photo.h;
  let maxX = -1;
  let maxY = -1;
  for (let y = 0; y < photo.h; y += 1) {
    for (let x = 0; x < photo.w; x += 1) {
      if (photo.masks[y * photo.w + x] !== 1) {
        continue;
      }
      if (x < minX) minX = x;
      if (y < minY) minY = y;
      if (x > maxX) maxX = x;
      if (y > maxY) maxY = y;
    }
  }
  if (maxX < 0) {
    return null;
  }
  return [minX, minY, maxX, maxY];
}

function renderInspect(photo) {
  const box = boundingBox(photo);
  const boxText = box === null ? "none" : box.join(",");
  return `OK INSPECT ${photo.pid} w=${photo.w} h=${photo.h} ` +
    `subject=${subjectCount(photo)} coverage=${coverageBp(photo)} ` +
    `removed=${removedCount(photo)} mean=${meanColor(photo)} ` +
    `p50=${percentile(photo, 50)} p90=${percentile(photo, 90)} bbox=${boxText}`;
}

module.exports = {
  subjectCount,
  removedCount,
  coverageBp,
  subjectColors,
  meanColor,
  percentile,
  boundingBox,
  renderInspect,
};
