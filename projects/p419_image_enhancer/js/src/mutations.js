const { clamp, divTrunc, luma } = require("./analytics");
const { MAX_DIM, MAX_IMAGES, parseArgs, parseIntStrict, validId } = require("./parser");
const { Image } = require("./store");

function err(code) {
  return "ERR " + code;
}

function create(store, history, tokens) {
  if (tokens.length !== 7) {
    return err("BAD_ARGS");
  }
  const iid = tokens[1];
  if (!validId(iid)) {
    return err("BAD_ID");
  }
  const nums = parseArgs(tokens.slice(2), 5);
  if (nums === null) {
    return err("BAD_ARGS");
  }
  const [w, h, r, g, b] = nums;
  if (w < 1 || w > MAX_DIM || h < 1 || h > MAX_DIM) {
    return err("RANGE");
  }
  if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
    return err("RANGE");
  }
  if (store.has(iid)) {
    return err("DUP_ID");
  }
  if (store.count() >= MAX_IMAGES) {
    return err("CAPACITY");
  }
  history.record(iid, null);
  const pixels = [];
  for (let i = 0; i < w * h; i += 1) {
    pixels.push(r, g, b);
  }
  store.add(new Image(iid, w, h, pixels));
  return `OK CREATE ${iid} ${w} ${h}`;
}

function setPixel(store, history, tokens) {
  if (tokens.length !== 7) {
    return err("BAD_ARGS");
  }
  const iid = tokens[1];
  if (!validId(iid)) {
    return err("BAD_ID");
  }
  const nums = parseArgs(tokens.slice(2), 5);
  if (nums === null) {
    return err("BAD_ARGS");
  }
  const image = store.get(iid);
  if (image === null) {
    return err("NO_IMAGE");
  }
  const [x, y, r, g, b] = nums;
  if (x < 0 || x >= image.w || y < 0 || y >= image.h) {
    return err("RANGE");
  }
  if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
    return err("RANGE");
  }
  history.record(iid, image.clone());
  image.put(x, y, r, g, b);
  return `OK SET ${iid} ${x} ${y}`;
}

function adjust(store, history, tokens) {
  if (tokens.length !== 5) {
    return err("BAD_ARGS");
  }
  const iid = tokens[1];
  if (!validId(iid)) {
    return err("BAD_ID");
  }
  const nums = parseArgs(tokens.slice(2), 3);
  if (nums === null) {
    return err("BAD_ARGS");
  }
  const image = store.get(iid);
  if (image === null) {
    return err("NO_IMAGE");
  }
  const [bright, contrastBp, satBp] = nums;
  if (bright < -255 || bright > 255 || contrastBp < 0 || contrastBp > 20000 || satBp < 0 || satBp > 20000) {
    return err("RANGE");
  }
  history.record(iid, image.clone());
  for (let pos = 0; pos < image.pix.length; pos += 3) {
    let r = clamp(128 + divTrunc((image.pix[pos] - 128) * contrastBp, 10000) + bright);
    let g = clamp(128 + divTrunc((image.pix[pos + 1] - 128) * contrastBp, 10000) + bright);
    let b = clamp(128 + divTrunc((image.pix[pos + 2] - 128) * contrastBp, 10000) + bright);
    const gray = luma(r, g, b);
    r = clamp(gray + divTrunc((r - gray) * satBp, 10000));
    g = clamp(gray + divTrunc((g - gray) * satBp, 10000));
    b = clamp(gray + divTrunc((b - gray) * satBp, 10000));
    image.pix[pos] = r;
    image.pix[pos + 1] = g;
    image.pix[pos + 2] = b;
  }
  return `OK ADJUST ${iid} ${image.w} ${image.h}`;
}

function applyFilter(store, history, tokens) {
  if (tokens.length < 3) {
    return err("BAD_ARGS");
  }
  const iid = tokens[1];
  if (!validId(iid)) {
    return err("BAD_ID");
  }
  const image = store.get(iid);
  if (image === null) {
    return err("NO_IMAGE");
  }
  const name = tokens[2];
  if (!["invert", "gray", "sepia", "threshold"].includes(name)) {
    return err("FILTER");
  }
  let arg = 0;
  if (name === "threshold") {
    if (tokens.length !== 4) {
      return err("BAD_ARGS");
    }
    const value = parseIntStrict(tokens[3]);
    if (value === null) {
      return err("BAD_ARGS");
    }
    if (value < 0 || value > 255) {
      return err("RANGE");
    }
    arg = value;
  } else if (tokens.length !== 3) {
    return err("BAD_ARGS");
  }
  history.record(iid, image.clone());
  for (let pos = 0; pos < image.pix.length; pos += 3) {
    const r = image.pix[pos];
    const g = image.pix[pos + 1];
    const b = image.pix[pos + 2];
    if (name === "invert") {
      image.pix[pos] = 255 - r;
      image.pix[pos + 1] = 255 - g;
      image.pix[pos + 2] = 255 - b;
    } else if (name === "gray") {
      const value = luma(r, g, b);
      image.pix[pos] = value;
      image.pix[pos + 1] = value;
      image.pix[pos + 2] = value;
    } else if (name === "sepia") {
      image.pix[pos] = clamp(Math.floor((r * 3930 + g * 7690 + b * 1680) / 10000));
      image.pix[pos + 1] = clamp(Math.floor((r * 3490 + g * 6860 + b * 1680) / 10000));
      image.pix[pos + 2] = clamp(Math.floor((r * 2720 + g * 5340 + b * 1310) / 10000));
    } else {
      const value = luma(r, g, b) >= arg ? 255 : 0;
      image.pix[pos] = value;
      image.pix[pos + 1] = value;
      image.pix[pos + 2] = value;
    }
  }
  return `OK FILTER ${iid} ${name}`;
}

function crop(store, history, tokens) {
  if (tokens.length !== 7) {
    return err("BAD_ARGS");
  }
  const nums = parseArgs(tokens.slice(3), 4);
  if (nums === null) {
    return err("BAD_ARGS");
  }
  const [x, y, w, h] = nums;
  const image = store.get(tokens[1]);
  if (image === null) {
    return err("NO_IMAGE");
  }
  if (x < 0 || y < 0 || w < 1 || h < 1 || x + w > image.w || y + h > image.h) {
    return err("RANGE");
  }
  history.record(image.iid, image.clone());
  const pixels = [];
  for (let yy = y; yy < y + h; yy += 1) {
    for (let xx = x; xx < x + w; xx += 1) {
      const pixel = image.pixel(xx, yy);
      pixels.push(pixel[0], pixel[1], pixel[2]);
    }
  }
  store.images.set(image.iid, new Image(image.iid, w, h, pixels));
  return `OK CROP ${image.iid} ${w} ${h}`;
}

function resize(store, history, tokens) {
  if (tokens.length !== 5) {
    return err("BAD_ARGS");
  }
  const nums = parseArgs(tokens.slice(3), 2);
  if (nums === null) {
    return err("BAD_ARGS");
  }
  const [nw, nh] = nums;
  const image = store.get(tokens[1]);
  if (image === null) {
    return err("NO_IMAGE");
  }
  if (nw < 1 || nw > MAX_DIM || nh < 1 || nh > MAX_DIM) {
    return err("RANGE");
  }
  history.record(image.iid, image.clone());
  const pixels = [];
  for (let yy = 0; yy < nh; yy += 1) {
    const sy = Math.floor((yy * image.h) / nh);
    for (let xx = 0; xx < nw; xx += 1) {
      const sx = Math.floor((xx * image.w) / nw);
      const pixel = image.pixel(sx, sy);
      pixels.push(pixel[0], pixel[1], pixel[2]);
    }
  }
  store.images.set(image.iid, new Image(image.iid, nw, nh, pixels));
  return `OK RESIZE ${image.iid} ${nw} ${nh}`;
}

function transform(store, history, tokens) {
  if (tokens.length < 3) {
    return err("BAD_ARGS");
  }
  const iid = tokens[1];
  if (!validId(iid)) {
    return err("BAD_ID");
  }
  const mode = tokens[2];
  if (mode === "CROP") {
    return crop(store, history, tokens);
  }
  if (mode === "RESIZE") {
    return resize(store, history, tokens);
  }
  if (mode === "DELETE") {
    if (tokens.length !== 3) {
      return err("BAD_ARGS");
    }
    const image = store.get(iid);
    if (image === null) {
      return err("NO_IMAGE");
    }
    history.record(iid, image.clone());
    store.remove(iid);
    return `OK DELETE ${iid}`;
  }
  return err("BAD_ARGS");
}

function execute(store, history, tokens) {
  const command = tokens[0];
  if (command === "CREATE") {
    return create(store, history, tokens);
  }
  if (command === "SET") {
    return setPixel(store, history, tokens);
  }
  if (command === "ADJUST") {
    return adjust(store, history, tokens);
  }
  if (command === "FILTER") {
    return applyFilter(store, history, tokens);
  }
  if (command === "TRANSFORM") {
    return transform(store, history, tokens);
  }
  return err("UNKNOWN_CMD");
}

module.exports = { execute };
