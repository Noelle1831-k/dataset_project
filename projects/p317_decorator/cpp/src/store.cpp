#include "app.hpp"

int footprint_width(const Asset &asset, const Deco &deco) {
    return asset.w * deco.scale;
}

int footprint_height(const Asset &asset, const Deco &deco) {
    return asset.h * deco.scale;
}

int deco_area(const Asset &asset, const Deco &deco) {
    return footprint_width(asset, deco) * footprint_height(asset, deco);
}

bool intersects(const Asset &asset, const Deco &deco, int x1, int y1, int x2, int y2) {
    int right = deco.x + footprint_width(asset, deco) - 1;
    int bottom = deco.y + footprint_height(asset, deco) - 1;
    return deco.x <= x2 && right >= x1 && deco.y <= y2 && bottom >= y1;
}

Snapshot Store::snapshot() const {
    Snapshot snap;
    snap.assets = assets;
    snap.decos = decos;
    return snap;
}

void Store::restore(const Snapshot &snap) {
    assets = snap.assets;
    decos = snap.decos;
}

int Store::add_asset(const std::string &id, const std::string &kind, int w, int h, const std::string &color) {
    Asset asset;
    asset.kind = kind;
    asset.color = color;
    asset.w = w;
    asset.h = h;
    assets[id] = asset;
    return w * h;
}

int Store::add_deco(const std::string &id, const std::string &asset_id, int x, int y, int scale) {
    Deco deco;
    deco.asset = asset_id;
    deco.x = x;
    deco.y = y;
    deco.scale = scale;
    decos[id] = deco;
    return deco_area(assets.at(asset_id), deco);
}

void Store::move_deco(const std::string &id, int x, int y) {
    Deco &deco = decos.at(id);
    deco.x = x;
    deco.y = y;
}

int Store::scale_deco(const std::string &id, int scale) {
    Deco &deco = decos.at(id);
    deco.scale = scale;
    return deco_area(assets.at(deco.asset), deco);
}

void Store::delete_deco(const std::string &id) {
    decos.erase(id);
}

std::vector<std::string> Store::deco_ids() const {
    std::vector<std::string> ids;
    for (const auto &entry : decos) {
        ids.push_back(entry.first);
    }
    return ids;
}

DecoRecord Store::record(const std::string &id) const {
    const Deco &deco = decos.at(id);
    const Asset &asset = assets.at(deco.asset);
    DecoRecord out;
    out.id = id;
    out.asset = deco.asset;
    out.kind = asset.kind;
    out.color = asset.color;
    out.x = deco.x;
    out.y = deco.y;
    out.scale = deco.scale;
    out.area = footprint_width(asset, deco) * footprint_height(asset, deco);
    return out;
}

std::vector<DecoRecord> Store::all_records() const {
    std::vector<DecoRecord> records;
    for (const auto &entry : decos) {
        records.push_back(record(entry.first));
    }
    return records;
}
