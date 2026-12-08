/* Indexed piece repository with cloneable snapshot support. */
const { collectCells, sortShapes } = require("./search");

function createRegistry() {
  const shapes = new Map();

  function clear() {
    shapes.clear();
  }

  function find(pieceId) {
    return shapes.get(pieceId);
  }

  function add(shape) {
    shapes.set(shape.id, shape);
  }

  function remove(pieceId) {
    const shape = shapes.get(pieceId);
    if (shape !== undefined) {
      shapes.delete(pieceId);
    }
    return shape;
  }

  function count() {
    return shapes.size;
  }

  function usedCells() {
    let total = 0;
    for (const shape of shapes.values()) {
      total += shape.n;
    }
    return total;
  }

  function occupancy(ignoreId) {
    const values = [];
    for (const [pieceId, shape] of shapes.entries()) {
      if (pieceId !== ignoreId) {
        values.push(shape);
      }
    }
    return collectCells(values);
  }

  function collides(cells, ignoreId) {
    const occupied = occupancy(ignoreId);
    for (const cell of cells) {
      if (occupied.has(cell[0] + ":" + cell[1])) {
        return true;
      }
    }
    return false;
  }

  function sortedShapes() {
    return sortShapes([...shapes.values()]);
  }

  function snapshot() {
    const saved = {};
    for (const [pieceId, shape] of shapes.entries()) {
      saved[pieceId] = { ...shape, cells: shape.cells.map((cell) => cell.slice()) };
    }
    return saved;
  }

  function restore(saved) {
    shapes.clear();
    for (const pieceId of Object.keys(saved)) {
      const shape = saved[pieceId];
      shapes.set(pieceId, { ...shape, cells: shape.cells.map((cell) => cell.slice()) });
    }
  }

  return { clear, find, add, remove, count, usedCells, occupancy, collides,
    sortedShapes, snapshot, restore };
}

module.exports = { createRegistry };
