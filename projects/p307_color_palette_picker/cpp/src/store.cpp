#include "app.hpp"

bool Store::has(const std::string &pid) const
{
    return photos.find(pid) != photos.end();
}

Photo *Store::get(const std::string &pid)
{
    auto found = photos.find(pid);
    if (found == photos.end()) {
        return NULL;
    }
    return &found->second;
}

void Store::insert(const Photo &photo)
{
    if (!has(photo.pid)) {
        order.push_back(photo.pid);
    }
    photos[photo.pid] = photo;
}

bool Store::remove(const std::string &pid)
{
    if (!has(pid)) {
        return false;
    }
    photos.erase(pid);
    for (std::size_t i = 0; i < order.size(); i += 1) {
        if (order[i] == pid) {
            order.erase(order.begin() + static_cast<std::ptrdiff_t>(i));
            break;
        }
    }
    return true;
}

int Store::photo_count() const
{
    return static_cast<int>(photos.size());
}

std::vector<const Photo *> Store::all_photos() const
{
    std::vector<const Photo *> result;
    for (std::size_t i = 0; i < order.size(); i += 1) {
        auto found = photos.find(order[i]);
        if (found != photos.end()) {
            result.push_back(&found->second);
        }
    }
    return result;
}

int Store::palette_count() const
{
    int done = 0;
    std::vector<const Photo *> rows = all_photos();
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        if (rows[i]->has_palette) {
            done += 1;
        }
    }
    return done;
}

Snapshot Store::snapshot() const
{
    Snapshot snap;
    snap.photos = photos;
    snap.order = order;
    return snap;
}

void Store::restore(const Snapshot &snap)
{
    photos = snap.photos;
    order = snap.order;
}
