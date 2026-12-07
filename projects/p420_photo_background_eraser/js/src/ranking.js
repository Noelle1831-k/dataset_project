"use strict";

const DIRS = [[1, 0], [-1, 0], [0, 1], [0, -1]];

function labelComponents(canvas) {
  const seen = new Array(canvas.w * canvas.h).fill(false);
  const comps = [];
  for (let y = 0; y < canvas.h; y += 1) {
    for (let x = 0; x < canvas.w; x += 1) {
      if (canvas.get(x, y) !== 1) {
        continue;
      }
      if (seen[canvas.index(x, y)]) {
        continue;
      }
      let area = 0;
      let minx = x;
      let miny = y;
      seen[canvas.index(x, y)] = true;
      const stack = [[x, y]];
      while (stack.length > 0) {
        const cell = stack.pop();
        const cx = cell[0];
        const cy = cell[1];
        area += 1;
        if (cx < minx) {
          minx = cx;
        }
        if (cy < miny) {
          miny = cy;
        }
        for (const dir of DIRS) {
          const nx = cx + dir[0];
          const ny = cy + dir[1];
          if (!canvas.inside(nx, ny)) {
            continue;
          }
          if (canvas.get(nx, ny) !== 1) {
            continue;
          }
          const idx = canvas.index(nx, ny);
          if (seen[idx]) {
            continue;
          }
          seen[idx] = true;
          stack.push([nx, ny]);
        }
      }
      comps.push({ area: area, minx: minx, miny: miny });
    }
  }
  return comps;
}

function compareComponents(left, right) {
  if (left.area !== right.area) {
    return right.area - left.area;
  }
  if (left.miny !== right.miny) {
    return left.miny - right.miny;
  }
  return left.minx - right.minx;
}

function rankComponents(canvas, depth) {
  const comps = labelComponents(canvas);
  comps.sort(compareComponents);
  if (depth < comps.length) {
    return comps.slice(0, depth);
  }
  return comps;
}

function rankLine(canvas, depth) {
  const comps = rankComponents(canvas, depth);
  const parts = ["RANK", String(comps.length)];
  for (const comp of comps) {
    const token = String(comp.area) + ":" + String(comp.minx) + "," + String(comp.miny);
    parts.push(token);
  }
  return parts.join(" ");
}

module.exports = { labelComponents, compareComponents, rankComponents, rankLine };
