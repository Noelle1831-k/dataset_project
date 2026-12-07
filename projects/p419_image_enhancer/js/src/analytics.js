function clamp(value) {
  if (value < 0) {
    return 0;
  }
  if (value > 255) {
    return 255;
  }
  return value;
}

function divTrunc(numerator, denominator) {
  if (numerator >= 0) {
    return Math.floor(numerator / denominator);
  }
  return -Math.floor(-numerator / denominator);
}

function luma(r, g, b) {
  return Math.floor((299 * r + 587 * g + 114 * b) / 1000);
}

function imageStats(image) {
  const count = image.w * image.h;
  let sumR = 0;
  let sumG = 0;
  let sumB = 0;
  let sumL = 0;
  let minL = 255;
  let maxL = 0;
  let check = 0;
  const values = [];
  for (let pos = 0; pos < image.pix.length; pos += 3) {
    const r = image.pix[pos];
    const g = image.pix[pos + 1];
    const b = image.pix[pos + 2];
    const value = luma(r, g, b);
    sumR += r;
    sumG += g;
    sumB += b;
    sumL += value;
    check += r + g * 256 + b * 65536;
    values.push(value);
    if (value < minL) {
      minL = value;
    }
    if (value > maxL) {
      maxL = value;
    }
  }
  values.sort((a, b) => a - b);
  let median = values[Math.floor(count / 2)];
  if (count % 2 === 0) {
    median = Math.floor((values[count / 2 - 1] + values[count / 2]) / 2);
  }
  return {
    n: count, sumR, sumG, sumB,
    avgR: Math.floor(sumR / count), avgG: Math.floor(sumG / count),
    avgB: Math.floor(sumB / count), avgL: Math.floor(sumL / count),
    medL: median, minL, maxL, check,
  };
}

function histogram(image) {
  const bins = [0, 0, 0, 0, 0, 0, 0, 0];
  for (let pos = 0; pos < image.pix.length; pos += 3) {
    const value = luma(image.pix[pos], image.pix[pos + 1], image.pix[pos + 2]);
    bins[Math.floor(value / 32)] += 1;
  }
  return bins;
}

module.exports = { clamp, divTrunc, luma, imageStats, histogram };
