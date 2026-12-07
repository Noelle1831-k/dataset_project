"use strict";

class Body {
  constructor(bodyId, mass, x, y, vx, vy) {
    this.bodyId = bodyId;
    this.mass = mass;
    this.x = x;
    this.y = y;
    this.vx = vx;
    this.vy = vy;
  }

  clone() {
    return new Body(this.bodyId, this.mass, this.x, this.y, this.vx, this.vy);
  }

  speed2() {
    return this.vx * this.vx + this.vy * this.vy;
  }

  energy() {
    return this.mass * this.speed2();
  }
}

class Environment {
  constructor(envId, width, height, gravity, friction) {
    this.envId = envId;
    this.width = width;
    this.height = height;
    this.gravity = gravity;
    this.friction = friction;
    this.tick = 0;
    this.bodies = new Map();
    this.history = [];
  }

  bodyList() {
    return Array.from(this.bodies.values());
  }

  cloneBodies() {
    const copy = new Map();
    for (const [key, body] of this.bodies.entries()) {
      copy.set(key, body.clone());
    }
    return copy;
  }
}

class Snapshot {
  constructor(tick, bodies) {
    this.tick = tick;
    this.bodies = bodies;
  }
}

function createEnvironment(environments, envId, width, height, gravity, friction) {
  const env = new Environment(envId, width, height, gravity, friction);
  environments.set(envId, env);
  return env;
}

function getEnvironment(environments, envId) {
  return environments.get(envId);
}

function getBody(env, bodyId) {
  return env.bodies.get(bodyId);
}

function addBody(env, body) {
  env.bodies.set(body.bodyId, body);
}

function removeBody(env, bodyId) {
  return env.bodies.delete(bodyId);
}

function snapshotEnvironment(env) {
  return new Snapshot(env.tick, env.cloneBodies());
}

function restoreEnvironment(env, snapshot) {
  env.tick = snapshot.tick;
  env.bodies = snapshot.bodies;
}

module.exports = {
  Body,
  Environment,
  Snapshot,
  createEnvironment,
  getEnvironment,
  getBody,
  addBody,
  removeBody,
  snapshotEnvironment,
  restoreEnvironment
};
