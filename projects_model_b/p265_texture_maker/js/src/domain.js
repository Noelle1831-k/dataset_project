function hash32(x, y, seed, salt) {
  let n = (Math.imul(x, 374761393) + Math.imul(y, 668265263)
    + Math.imul(seed, 1442695041) + Math.imul(salt, 2246822519)) >>> 0;
  n = Math.imul(n ^ (n >>> 13), 1274126177) >>> 0;
  return (n ^ (n >>> 16)) >>> 0;
}

function clamp8(value) {
  if (value < 0) return 0;
  if (value > 255) return 255;
  return value;
}

function createTexture(ident, width, height, seed) {
  const grid = [];
  for (let y = 0; y < height; y += 1) {
    for (let x = 0; x < width; x += 1) {
      grid.push(hash32(x, y, seed, 3) % 256);
    }
  }
  return { ident, width, height, seed, grid, revision: 0 };
}

function pixel(texture, x, y) {
  return texture.grid[y * texture.width + x];
}

function store(texture, x, y, value) {
  texture.grid[y * texture.width + x] = value;
}

function checksum(texture) {
  let total = 0;
  for (let y = 0; y < texture.height; y += 1) {
    for (let x = 0; x < texture.width; x += 1) {
      total += pixel(texture, x, y) * ((x + 1) * (y + 3) + 1);
    }
  }
  return total;
}

function edgeError(texture) {
  let total = 0;
  for (let y = 0; y < texture.height; y += 1) {
    total += Math.abs(pixel(texture, 0, y) - pixel(texture, texture.width - 1, y));
  }
  for (let x = 0; x < texture.width; x += 1) {
    total += Math.abs(pixel(texture, x, 0) - pixel(texture, x, texture.height - 1));
  }
  return total;
}

function cloneGrid(texture) {
  return texture.grid.slice();
}

module.exports = { hash32, clamp8, createTexture, pixel, store, checksum, edgeError, cloneGrid };
