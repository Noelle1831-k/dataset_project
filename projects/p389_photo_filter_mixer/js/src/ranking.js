"use strict";

const analytics = require("./analytics");

function pixelLumas(img) {
  const vals = [];
  for (let i = 0; i < img.n; i += 1) {
    const base = i * 3;
    vals.push(analytics.luma(img.px[base], img.px[base + 1], img.px[base + 2]));
  }
  return vals;
}

function better(lum, left, right) {
  if (lum[left] > lum[right]) {
    return true;
  }
  if (lum[left] === lum[right] && left < right) {
    return true;
  }
  return false;
}

function topIndices(img, k) {
  const lum = pixelLumas(img);
  const result = [];
  for (let idx = 0; idx < img.n; idx += 1) {
    if (result.length < k) {
      result.push(idx);
      let j = result.length - 1;
      while (j > 0) {
        const a = result[j - 1];
        const b = result[j];
        if (!better(lum, a, b)) {
          break;
        }
        result[j - 1] = b;
        result[j] = a;
        j -= 1;
      }
      continue;
    }
    const last = result[result.length - 1];
    if (!better(lum, idx, last)) {
      continue;
    }
    result[result.length - 1] = idx;
    let j = k - 1;
    while (j > 0) {
      const a = result[j - 1];
      const b = result[j];
      if (!better(lum, a, b)) {
        break;
      }
      result[j - 1] = b;
      result[j] = a;
      j -= 1;
    }
  }
  return { idxs: result, lum };
}

function renderTop(img, k) {
  const picked = topIndices(img, k);
  const rows = ["TOP " + img.id + " k=" + k];
  let rank = 1;
  for (const idx of picked.idxs) {
    const base = idx * 3;
    rows.push("PIX " + rank + " " + idx + " " + picked.lum[idx] + " " +
      img.px[base] + " " + img.px[base + 1] + " " + img.px[base + 2]);
    rank += 1;
  }
  return rows;
}

module.exports = { pixelLumas, topIndices, renderTop };
