from dataclasses import dataclass, field

MAX_SIDE = 64
MAX_STEP = 100


@dataclass
class Texture:
    """An 8-bit mutable pixel grid with deterministic dimensions."""
    ident: str
    width: int
    height: int
    seed: int
    grid: list = field(default_factory=list)
    revision: int = 0

    def pixel(self, x, y):
        return self.grid[y * self.width + x]

    def store(self, x, y, value):
        self.grid[y * self.width + x] = value


def hash32(x, y, seed, salt):
    """Stable uint32 coordinate mixer used by every language port."""
    n = (x * 374761393 + y * 668265263 + seed * 1442695041 + salt * 2246822519) & 0xffffffff
    n = ((n ^ (n >> 13)) * 1274126177) & 0xffffffff
    return (n ^ (n >> 16)) & 0xffffffff


def clamp8(value):
    if value < 0:
        return 0
    if value > 255:
        return 255
    return value


def create_texture(ident, width, height, seed):
    """Construct a seeded texture with a deterministic base field."""
    cells = [hash32(x, y, seed, 3) % 256 for y in range(height) for x in range(width)]
    return Texture(ident, width, height, seed, cells, 0)


def edge_error(texture):
    """Compute opposite-edge absolute differences for tiling feedback."""
    total = 0
    for y in range(texture.height):
        total += abs(texture.pixel(0, y) - texture.pixel(texture.width - 1, y))
    for x in range(texture.width):
        total += abs(texture.pixel(x, 0) - texture.pixel(x, texture.height - 1))
    return total


def checksum(texture):
    """Weighted position checksum, bounded safely for all ports."""
    total = 0
    for y in range(texture.height):
        for x in range(texture.width):
            weight = (x + 1) * (y + 3) + 1
            total += texture.pixel(x, y) * weight
    return total


def clone_grid(texture):
    return list(texture.grid)
