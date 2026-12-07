const { CliError } = require("./parser");
const store = require("./store");

function planDimensions(srcW, srcH, boxW, boxH, mode) {
  if (mode === "FIT") {
    const scaleW = Math.floor(boxW * 10000 / srcW);
    const scaleH = Math.floor(boxH * 10000 / srcH);
    const scale = scaleW < scaleH ? scaleW : scaleH;
    let outW = Math.floor(srcW * scale / 10000);
    let outH = Math.floor(srcH * scale / 10000);
    if (outW < 1) {
      outW = 1;
    }
    if (outH < 1) {
      outH = 1;
    }
    return [outW, outH];
  }
  return [boxW, boxH];
}

function addImage(state, imageId, fmt, srcW, srcH, boxW, boxH) {
  if (store.findImage(state, imageId) !== undefined) {
    throw new CliError("DUPLICATE_ID");
  }
  const [outW, outH] = planDimensions(srcW, srcH, boxW, boxH, "FIT");
  state.images.set(imageId, store.createImage(
    imageId, fmt, srcW, srcH, boxW, boxH, outW, outH));
  return ["ADD", imageId, outW, outH];
}

function configureImage(state, imageId, mode, algo) {
  const item = store.findImage(state, imageId);
  if (item === undefined) {
    throw new CliError("NOT_FOUND");
  }
  item.mode = mode;
  item.algo = algo;
  [item.outW, item.outH] = planDimensions(
    item.srcW, item.srcH, item.boxW, item.boxH, mode);
  item.status = "PENDING";
  item.outBytes = 0;
  item.saved = 0;
  return ["SET", imageId, mode, algo, item.outW, item.outH];
}

function resizeImage(state, imageId) {
  const item = store.findImage(state, imageId);
  if (item === undefined) {
    throw new CliError("NOT_FOUND");
  }
  if (item.status === "DONE") {
    throw new CliError("ALREADY_DONE");
  }
  item.outBytes = store.estimateBytes(item);
  item.saved = store.sourceBytes(item) - item.outBytes;
  item.status = "DONE";
  return ["RESIZE", imageId, item.outW, item.outH, item.outBytes, item.saved];
}

function deleteImage(state, imageId) {
  const item = store.findImage(state, imageId);
  if (item === undefined) {
    throw new CliError("NOT_FOUND");
  }
  state.images.delete(imageId);
  return ["DEL", imageId];
}

function applyMutation(state, command, args) {
  if (command === "ADD") {
    return addImage(state, args[0], args[1], args[2], args[3], args[4], args[5]);
  }
  if (command === "SET") {
    return configureImage(state, args[0], args[1], args[2]);
  }
  if (command === "RESIZE") {
    return resizeImage(state, args[0]);
  }
  return deleteImage(state, args[0]);
}

module.exports = { planDimensions, applyMutation };
