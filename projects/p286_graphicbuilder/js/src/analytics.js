"use strict";

function computeStats(shapes) {
  if (shapes.length === 0) {
    return [0, 0, 0, 0, 0, 0, 0];
  }
  let totalArea = 0;
  let totalOpacity = 0;
  let minX = shapes[0].x;
  let minY = shapes[0].y;
  let maxRight = shapes[0].x + shapes[0].w;
  let maxBottom = shapes[0].y + shapes[0].h;
  for (const shape of shapes) {
    totalArea += shape.w * shape.h;
    totalOpacity += shape.opacity;
    const left = shape.x;
    const top = shape.y;
    const right = left + shape.w;
    const bottom = top + shape.h;
    if (left < minX) {
      minX = left;
    }
    if (top < minY) {
      minY = top;
    }
    if (right > maxRight) {
      maxRight = right;
    }
    if (bottom > maxBottom) {
      maxBottom = bottom;
    }
  }
  const count = shapes.length;
  const bboxW = maxRight - minX;
  const bboxH = maxBottom - minY;
  const meanOpacity = Math.floor(totalOpacity / count);
  return [count, totalArea, minX, minY, bboxW, bboxH, meanOpacity];
}

function statsCommand(state, args) {
  if (args.length !== 0) {
    return "ERR SYNTAX";
  }
  return "STATS " + computeStats(state.shapes).join(" ");
}

module.exports = { computeStats, statsCommand };
