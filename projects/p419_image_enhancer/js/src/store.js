const { MAX_IMAGES } = require("./parser");

class Image {
  constructor(iid, w, h, pix) {
    this.iid = iid;
    this.w = w;
    this.h = h;
    this.pix = pix;
  }

  clone() {
    return new Image(this.iid, this.w, this.h, this.pix.slice());
  }

  offset(x, y) {
    return (y * this.w + x) * 3;
  }

  pixel(x, y) {
    const pos = this.offset(x, y);
    return [this.pix[pos], this.pix[pos + 1], this.pix[pos + 2]];
  }

  put(x, y, r, g, b) {
    const pos = this.offset(x, y);
    this.pix[pos] = r;
    this.pix[pos + 1] = g;
    this.pix[pos + 2] = b;
  }
}

class Store {
  constructor() {
    this.images = new Map();
  }

  count() {
    return this.images.size;
  }

  has(iid) {
    return this.images.has(iid);
  }

  get(iid) {
    const image = this.images.get(iid);
    return image === undefined ? null : image;
  }

  add(image) {
    if (this.images.size >= MAX_IMAGES) {
      return false;
    }
    this.images.set(image.iid, image);
    return true;
  }

  remove(iid) {
    return this.images.delete(iid);
  }

  ids() {
    return Array.from(this.images.keys()).sort((a, b) => (a < b ? -1 : a > b ? 1 : 0));
  }

  allImages() {
    return this.ids().map((iid) => this.images.get(iid));
  }
}

module.exports = { Image, Store };
