"use strict";

function spanBounds(scales) {
  if (scales.length === 0) {
    return { maxSpan: -1, minSpan: -1 };
  }
  let maxSpan = scales[0].span();
  let minSpan = scales[0].span();
  for (const scale of scales) {
    const width = scale.span();
    if (width > maxSpan) {
      maxSpan = width;
    }
    if (width < minSpan) {
      minSpan = width;
    }
  }
  return { maxSpan, minSpan };
}

function sumNotes(scales) {
  let total = 0;
  for (const scale of scales) {
    for (const value of scale.degrees) {
      total += value;
    }
  }
  return total;
}

function computeStats(store) {
  const scales = store.allScales();
  const count = scales.length;
  let plays = 0;
  let degSum = 0;
  let spanSum = 0;
  for (const scale of scales) {
    plays += scale.plays;
    degSum += scale.degreeCount();
    spanSum += scale.span();
  }
  let avgDeg = 0;
  let avgSpan = 0;
  if (count > 0) {
    avgDeg = Math.floor(degSum / count);
    avgSpan = Math.floor(spanSum / count);
  }
  const bounds = spanBounds(scales);
  let maxSpan = bounds.maxSpan;
  let minSpan = bounds.minSpan;
  if (count === 0) {
    maxSpan = 0;
    minSpan = 0;
  }
  return [
    ["count", count],
    ["plays", plays],
    ["avgdeg", avgDeg],
    ["avgspan", avgSpan],
    ["maxspan", maxSpan],
    ["minspan", minSpan],
    ["sumnotes", sumNotes(scales)],
  ];
}

function formatStats(store) {
  const payload = computeStats(store);
  const parts = ["STATS"];
  for (const pair of payload) {
    parts.push(pair[0] + "=" + String(pair[1]));
  }
  return parts.join(" ");
}

module.exports = { computeStats, formatStats, spanBounds };
