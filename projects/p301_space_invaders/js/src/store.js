// Core world state: entity container, projectile pool and grid bounds.

const MAX_ENTITIES = 500;
const MAX_PROJECTILES = 200;

class Entity {
  constructor(eid, kind, x, y, hp, score) {
    this.eid = eid;
    this.kind = kind;
    this.x = x;
    this.y = y;
    this.hp = hp;
    this.score = score;
    this.active = 1;
  }
}

class Shot {
  constructor(pid, owner, x, y, dy, power) {
    this.pid = pid;
    this.owner = owner;
    this.x = x;
    this.y = y;
    this.dy = dy;
    this.power = power;
  }
}

class World {
  constructor() {
    this.inited = 0;
    this.width = 10;
    this.height = 10;
    this.tick = 0;
    this.entities = [];
    this.shots = [];
    this.score = 0;
    this.kills = 0;
    this.losses = 0;
    this.nextPid = 1;
  }

  reset(width, height) {
    this.inited = 1;
    this.width = width;
    this.height = height;
    this.tick = 0;
    this.entities = [];
    this.shots = [];
    this.score = 0;
    this.kills = 0;
    this.losses = 0;
    this.nextPid = 1;
  }

  find(eid) {
    for (let i = 0; i < this.entities.length; i += 1) {
      const ent = this.entities[i];
      if (ent.eid === eid) {
        return ent;
      }
    }
    return null;
  }

  findShot(pid) {
    for (const shot of this.shots) {
      if (shot.pid === pid) {
        return shot;
      }
    }
    return null;
  }

  activeCount() {
    let n = 0;
    for (const ent of this.entities) {
      if (ent.active) {
        n += 1;
      }
    }
    return n;
  }

  kindCount(kind) {
    let n = 0;
    for (let i = 0; i < this.entities.length; i += 1) {
      const ent = this.entities[i];
      if (ent.active && ent.kind === kind) {
        n += 1;
      }
    }
    return n;
  }

  clamp(val) {
    if (val < 0) {
      return 0;
    }
    if (val > this.width - 1) {
      return this.width - 1;
    }
    return val;
  }

  clampY(val) {
    if (val < 0) {
      return 0;
    }
    if (val > this.height - 1) {
      return this.height - 1;
    }
    return val;
  }
}

module.exports = { MAX_ENTITIES, MAX_PROJECTILES, Entity, Shot, World };
