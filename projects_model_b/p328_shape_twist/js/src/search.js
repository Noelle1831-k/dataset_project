/* Predicate filters, occupancy scans and canonical piece ordering. */
function cellKey(x, y) {
  return x + ":" + y;
}

function sortShapes(shapes) {
  return shapes.slice().sort((left, right) => {
    if (left.id < right.id) {
      return -1;
    }
    if (left.id > right.id) {
      return 1;
    }
    return 0;
  });
}

function collectCells(shapes) {
  const occupied = new Set();
  for (const shape of shapes) {
    for (const cell of shape.cells) {
      occupied.add(cellKey(cell[0], cell[1]));
    }
  }
  return occupied;
}

function filterByKind(shapes, kind) {
  return shapes.filter((shape) => shape.kind === kind);
}

function rankBySize(shapes, limit) {
  return shapes.slice().sort((left, right) => {
    if (left.n !== right.n) {
      return right.n - left.n;
    }
    return left.id < right.id ? -1 : (left.id > right.id ? 1 : 0);
  }).slice(0, limit);
}

function scanSilhouette(mask) {
  const cells = [];
  for (let y = 0; y < mask.length; y += 1) {
    for (let x = 0; x < mask[y].length; x += 1) {
      if (mask[y][x] === 1) {
        cells.push(cellKey(x, y));
      }
    }
  }
  return cells;
}

module.exports = { cellKey, sortShapes, collectCells, filterByKind, rankBySize,
  scanSilhouette };
