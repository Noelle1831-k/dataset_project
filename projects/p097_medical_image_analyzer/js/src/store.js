// Entity containers, identifier indexing and state initialization.
const { severityBp, isMalignant } = require("./parser");

class Study {
  constructor(sid, modality, age, region) {
    this.sid = sid;
    this.modality = modality;
    this.age = age;
    this.region = region;
    this.lesions = [];
  }
}

class Lesion {
  constructor(lid, sid, area, contrast, margin, count) {
    this.lid = lid;
    this.sid = sid;
    this.area = area;
    this.contrast = contrast;
    this.margin = margin;
    this.count = count;
    this.recompute();
  }

  recompute() {
    this.sevBp = severityBp(this.area, this.contrast, this.margin, this.count);
    this.malignant = isMalignant(this.area, this.contrast, this.margin);
  }

  snapshot() {
    return {
      lid: this.lid,
      sid: this.sid,
      area: this.area,
      contrast: this.contrast,
      margin: this.margin,
      count: this.count,
    };
  }
}

class Store {
  constructor() {
    this.studies = {};
    this.lesions = {};
    this.order = [];
    this.undo = [];
  }

  reset() {
    this.studies = {};
    this.lesions = {};
    this.order = [];
    this.undo = [];
  }

  addStudy(study) {
    this.studies[study.sid] = study;
    this.order.push(study.sid);
  }

  addLesion(lesion) {
    this.lesions[lesion.lid] = lesion;
    const parent = this.studies[lesion.sid];
    if (parent !== undefined) {
      parent.lesions.push(lesion.lid);
    }
  }

  removeLesion(lid) {
    const lesion = this.lesions[lid];
    if (lesion === undefined) {
      return null;
    }
    delete this.lesions[lid];
    const parent = this.studies[lesion.sid];
    if (parent !== undefined) {
      const at = parent.lesions.indexOf(lid);
      if (at >= 0) {
        parent.lesions.splice(at, 1);
      }
    }
    return lesion;
  }

  lesionsOf(sid) {
    const study = this.studies[sid];
    if (study === undefined) {
      return [];
    }
    const found = [];
    for (let i = 0; i < study.lesions.length; i++) {
      const lesion = this.lesions[study.lesions[i]];
      if (lesion !== undefined) {
        found.push(lesion);
      }
    }
    return found;
  }

  allLesions() {
    const keys = Object.keys(this.lesions).sort();
    const found = [];
    for (let i = 0; i < keys.length; i++) {
      found.push(this.lesions[keys[i]]);
    }
    return found;
  }

  hasStudy(sid) {
    return Object.prototype.hasOwnProperty.call(this.studies, sid);
  }

  hasLesion(lid) {
    return Object.prototype.hasOwnProperty.call(this.lesions, lid);
  }
}

module.exports = { Study, Lesion, Store };
