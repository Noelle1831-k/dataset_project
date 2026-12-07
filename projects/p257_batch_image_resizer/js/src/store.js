const CHANNELS = { JPEG: 3, PNG: 4, GIF: 3 };
const FORMAT_BP = { JPEG: 3500, PNG: 6000, GIF: 5000 };
const ALGO_BP = { NEAREST: 10000, BILINEAR: 11000, LANCZOS: 12500 };

function createState() {
  return { images: new Map(), history: [] };
}

function cloneImages(images) {
  const copied = new Map();
  for (const [key, item] of images.entries()) {
    copied.set(key, { ...item });
  }
  return copied;
}

function findImage(state, imageId) {
  return state.images.get(imageId);
}

function createImage(imageId, fmt, srcW, srcH, boxW, boxH, outW, outH) {
  return {
    imageId, fmt, srcW, srcH, boxW, boxH,
    mode: "FIT", algo: "BILINEAR", status: "PENDING",
    outW, outH, outBytes: 0, saved: 0,
  };
}

function sourceBytes(item) {
  return item.srcW * item.srcH * CHANNELS[item.fmt];
}

function estimateBytes(item) {
  const pixels = item.outW * item.outH;
  let value = pixels * CHANNELS[item.fmt];
  value *= FORMAT_BP[item.fmt];
  value *= ALGO_BP[item.algo];
  value = Math.floor(value / 100000000);
  return value > 0 ? value : 1;
}

function sortedImages(state) {
  return [...state.images.values()].sort((left, right) =>
    left.imageId - right.imageId);
}

module.exports = {
  CHANNELS, FORMAT_BP, ALGO_BP, createState, cloneImages, findImage,
  createImage, sourceBytes, estimateBytes, sortedImages,
};
