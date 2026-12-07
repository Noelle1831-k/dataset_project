function luminance(color) {
  return Math.floor((299 * color.r + 587 * color.g + 114 * color.b) / 1000);
}

function colorInRange(color, low, high) {
  const value = luminance(color);
  return value >= low && value <= high;
}

function hasColor(colors, r, g, b) {
  let index = 0;
  while (index < colors.length) {
    const color = colors[index];
    if (color.r === r && color.g === g && color.b === b) {
      return true;
    }
    index += 1;
  }
  return false;
}

function filterRange(colors, low, high) {
  const selected = [];
  if (low > high) {
    return selected;
  }
  let index = 0;
  while (index < colors.length) {
    const color = colors[index];
    if (colorInRange(color, low, high)) {
      selected.push({ index: index, color: color });
    }
    index += 1;
  }
  return selected;
}

module.exports = { luminance, colorInRange, hasColor, filterRange };
