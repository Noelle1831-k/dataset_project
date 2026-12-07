const { ProtocolError, decodeId, toInt } = require("./lexer");
const { createTexture, checksum, clamp8, hash32 } = require("./domain");

function createOps(registry, journal) {
  function create(args) {
    const ident = decodeId(args[0]);
    const width = toInt(args[1], 1, 64);
    const height = toInt(args[2], 1, 64);
    const seed = toInt(args[3], 0, 2147483647);
    if (!registry.add(createTexture(ident, width, height, seed))) {
      throw new ProtocolError("EXISTS");
    }
    return [`OK CREATE ${ident} ${width} ${height}`];
  }

  function brush(args) {
    const texture = registry.get(decodeId(args[0]));
    const x = toInt(args[1], 0, texture.width - 1);
    const y = toInt(args[2], 0, texture.height - 1);
    const radius = toInt(args[3], 0, 16);
    const value = toInt(args[4], 0, 255);
    const mode = args[5].toUpperCase();
    if (!["SET", "ADD", "SUB", "MAX"].includes(mode)) throw new ProtocolError("MODE");
    journal.record(texture, "BRUSH");
    let changed = 0;
    for (let py = Math.max(0, y - radius); py < Math.min(texture.height, y + radius + 1); py += 1) {
      for (let px = Math.max(0, x - radius); px < Math.min(texture.width, x + radius + 1); px += 1) {
        if ((px - x) ** 2 + (py - y) ** 2 > radius * radius) continue;
        const old = texture.grid[py * texture.width + px];
        let next = value;
        if (mode === "ADD") next = clamp8(old + value);
        if (mode === "SUB") next = clamp8(old - value);
        if (mode === "MAX") next = Math.max(old, value);
        if (next !== old) {
          texture.grid[py * texture.width + px] = next;
          changed += 1;
        }
      }
    }
    texture.revision += 1;
    return [`OK BRUSH ${texture.ident} ${changed} ${checksum(texture)}`];
  }

  function noise(args) {
    const texture = registry.get(decodeId(args[0]));
    const scale = toInt(args[1], 1, 32);
    const intensity = toInt(args[2], 0, 128);
    const bias = toInt(args[3], -64, 64);
    journal.record(texture, "NOISE");
    const span = 2 * intensity + 1;
    let changed = 0;
    for (let y = 0; y < texture.height; y += 1) {
      for (let x = 0; x < texture.width; x += 1) {
        const cell = hash32(Math.floor(x / scale), Math.floor(y / scale), texture.seed, 11);
        const delta = (cell % span) - intensity + bias;
        const old = texture.grid[y * texture.width + x];
        const next = clamp8(old + delta);
        if (next !== old) {
          texture.grid[y * texture.width + x] = next;
          changed += 1;
        }
      }
    }
    texture.revision += 1;
    return [`OK NOISE ${texture.ident} ${changed} ${Math.min(...texture.grid)} ${Math.max(...texture.grid)}`];
  }

  function blend(args) {
    const target = registry.get(decodeId(args[0]));
    const source = registry.get(decodeId(args[1]));
    const mode = args[2].toUpperCase();
    const weight = toInt(args[3], 0, 100);
    if (!["MIX", "ADD", "MUL", "DIFF"].includes(mode)) throw new ProtocolError("MODE");
    if (target.width !== source.width || target.height !== source.height) {
      throw new ProtocolError("STATE");
    }
    journal.record(target, "BLEND");
    for (let y = 0; y < target.height; y += 1) {
      for (let x = 0; x < target.width; x += 1) {
        const a = target.grid[y * target.width + x];
        const b = source.grid[y * source.width + x];
        let next = Math.abs(a - b);
        if (mode === "MIX") next = Math.floor((a * weight + b * (100 - weight)) / 100);
        if (mode === "ADD") next = Math.min(255, a + b);
        if (mode === "MUL") next = Math.floor(a * b / 255);
        target.grid[y * target.width + x] = next;
      }
    }
    target.revision += 1;
    return [`OK BLEND ${target.ident} ${mode} ${checksum(target)}`];
  }

  function rollback(args) {
    const texture = registry.get(decodeId(args[0]));
    const steps = toInt(args[1], 1, 100);
    journal.restore(texture, steps);
    return [`OK ROLLBACK ${texture.ident} ${steps} ${checksum(texture)}`];
  }

  return { create, brush, noise, blend, rollback };
}

module.exports = { createOps };
