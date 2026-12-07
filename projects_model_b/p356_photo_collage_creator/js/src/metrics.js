"use strict";

function rectangleIntersection(left, right) {
  const dx = Math.min(left.x + left.w, right.x + right.w) - Math.max(left.x, right.x);
  const dy = Math.min(left.y + left.h, right.y + right.h) - Math.max(left.y, right.y);
  if (dx <= 0 || dy <= 0) {
    return 0;
  }
  return dx * dy;
}

function overlapArea(placements) {
  let total = 0;
  const identifiers = Array.from(placements.keys()).sort();
  for (let leftIndex = 0; leftIndex < identifiers.length; leftIndex += 1) {
    const left = placements.get(identifiers[leftIndex]);
    for (let rightIndex = leftIndex + 1; rightIndex < identifiers.length; rightIndex += 1) {
      total += rectangleIntersection(left, placements.get(identifiers[rightIndex]));
    }
  }
  return total;
}

function percentile(sortedValues, percent) {
  if (sortedValues.length === 0) {
    return 0;
  }
  const index = Math.floor(((sortedValues.length - 1) * percent) / 100);
  return sortedValues[index];
}

function calculate(canvas) {
  const identifiers = Array.from(canvas.placements.keys()).sort();
  const areas = identifiers.map((imageId) => {
    const placement = canvas.placements.get(imageId);
    return placement.w * placement.h;
  });
  areas.sort((left, right) => left - right);
  let totalArea = 0;
  for (const area of areas) {
    totalArea += area;
  }
  const count = areas.length;
  const capacity = canvas.width * canvas.height;
  const overlap = overlapArea(canvas.placements);
  const coverageBp = Math.min(10000, Math.floor((totalArea * 10000) / capacity));
  const overlapBp = Math.floor((overlap * 10000) / capacity);
  const meanArea = count > 0 ? Math.floor(totalArea / count) : 0;
  const medianArea = count > 0 ? percentile(areas, 50) : 0;
  const p90Area = percentile(areas, 90);
  let outliers = 0;
  if (count >= 3) {
    for (const area of areas) {
      if (area > meanArea * 2) {
        outliers += 1;
      }
    }
  }
  const score = Math.max(0, coverageBp - Math.min(coverageBp, overlapBp * 2));
  return {
    images: count,
    area: totalArea,
    coverageBp,
    overlap,
    meanArea,
    medianArea,
    p90Area,
    outliers,
    score,
  };
}

function renderItem(placement) {
  return "ITEM " + placement.imageId + " x=" + placement.x +
    " y=" + placement.y + " w=" + placement.w + " h=" + placement.h +
    " rotation=" + placement.rotation + " border=" + placement.border +
    " area=" + (placement.w * placement.h);
}

function renderReport(canvasId, values, background) {
  return "REPORT " + canvasId + " images=" + values.images +
    " area=" + values.area + " coverage_bp=" + values.coverageBp +
    " overlap=" + values.overlap + " mean_area=" + values.meanArea +
    " median_area=" + values.medianArea + " p90_area=" + values.p90Area +
    " outliers=" + values.outliers + " score=" + values.score +
    " bg=" + background;
}

function renderCreate(canvas) {
  return "OK CREATE " + canvas.canvasId + " " + canvas.width + " " + canvas.height + " " + canvas.background;
}

function renderPlace(canvasId, placement) {
  return "OK PLACE " + canvasId + " " + placement.imageId + " x=" + placement.x +
    " y=" + placement.y + " w=" + placement.w + " h=" + placement.h +
    " rotation=0 border=0";
}

function renderAdjust(canvasId, imageId, field, value) {
  return "OK ADJUST " + canvasId + " " + imageId + " " + field + "=" + value;
}

module.exports = {
  rectangleIntersection,
  overlapArea,
  percentile,
  calculate,
  renderItem,
  renderReport,
  renderCreate,
  renderPlace,
  renderAdjust,
};
