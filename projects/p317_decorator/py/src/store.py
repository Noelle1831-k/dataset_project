"""Entity containers and derived footprint geometry for Decorator."""


def footprint(asset, deco):
    side_w = asset["w"] * deco["scale"]
    side_h = asset["h"] * deco["scale"]
    return side_w, side_h


def area(asset, deco):
    side_w, side_h = footprint(asset, deco)
    return side_w * side_h


def intersects(asset, deco, x1, y1, x2, y2):
    width, height = footprint(asset, deco)
    right = deco["x"] + width - 1
    bottom = deco["y"] + height - 1
    return deco["x"] <= x2 and right >= x1 and deco["y"] <= y2 and bottom >= y1


class Store:
    def __init__(self):
        self.assets = {}
        self.decos = {}

    def snapshot(self):
        assets = {key: dict(value) for key, value in self.assets.items()}
        decos = {key: dict(value) for key, value in self.decos.items()}
        return assets, decos

    def restore(self, snap):
        assets, decos = snap
        self.assets = {key: dict(value) for key, value in assets.items()}
        self.decos = {key: dict(value) for key, value in decos.items()}

    def add_asset(self, ident, kind, width, height, color):
        self.assets[ident] = {
            "kind": kind,
            "w": width,
            "h": height,
            "color": color,
        }
        return width * height

    def add_deco(self, ident, asset_id, x, y, scale):
        self.decos[ident] = {
            "asset": asset_id,
            "x": x,
            "y": y,
            "scale": scale,
        }
        asset = self.assets[asset_id]
        return area(asset, self.decos[ident])

    def move_deco(self, ident, x, y):
        self.decos[ident]["x"] = x
        self.decos[ident]["y"] = y

    def scale_deco(self, ident, scale):
        self.decos[ident]["scale"] = scale
        asset = self.assets[self.decos[ident]["asset"]]
        return area(asset, self.decos[ident])

    def delete_deco(self, ident):
        del self.decos[ident]

    def get_asset_of(self, ident):
        deco = self.decos[ident]
        return self.assets[deco["asset"]]

    def deco_ids(self):
        return sorted(self.decos.keys())

    def record(self, ident):
        deco = self.decos[ident]
        asset = self.assets[deco["asset"]]
        width, height = footprint(asset, deco)
        return (
            ident,
            deco["asset"],
            asset["kind"],
            asset["color"],
            deco["x"],
            deco["y"],
            deco["scale"],
            width * height,
        )

    def all_records(self):
        return [self.record(ident) for ident in self.deco_ids()]
