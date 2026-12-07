#include "app.hpp"

static const ll LIMIT = 1000000;

static bool valid_id(ll id) {
    return id > 0;
}

static bool valid_geometry(ll x, ll y, ll w, ll h, ll color, ll opacity) {
    if (!within(x, -LIMIT, LIMIT) || !within(y, -LIMIT, LIMIT)) {
        return false;
    }
    if (!within(w, 1, LIMIT) || !within(h, 1, LIMIT)) {
        return false;
    }
    if (!within(color, 0, 255) || !within(opacity, 1, 1000)) {
        return false;
    }
    return true;
}

std::string add_shape(State &state, const std::vector<std::string> &args) {
    if (!require_count(args, 8)) {
        return "ERR SYNTAX";
    }
    std::vector<ll> values;
    if (!integer_args(args, values)) {
        return "ERR SYNTAX";
    }
    ll id = values[0];
    ll layer = values[1];
    ll x = values[2];
    ll y = values[3];
    ll w = values[4];
    ll h = values[5];
    ll color = values[6];
    ll opacity = values[7];
    if (!valid_id(id) || !within(layer, 0, 9)) {
        return "ERR DOMAIN";
    }
    if (!valid_geometry(x, y, w, h, color, opacity)) {
        return "ERR DOMAIN";
    }
    if (find_index(state.shapes, id) >= 0) {
        return "ERR EXISTS";
    }
    record_add(state, id);
    state.shapes.push_back(make_shape(id, layer, x, y, w, h, color, opacity));
    return "OK " + std::to_string(id);
}

std::string update_shape(State &state, const std::vector<std::string> &args) {
    if (!require_count(args, 7)) {
        return "ERR SYNTAX";
    }
    std::vector<ll> values;
    if (!integer_args(args, values)) {
        return "ERR SYNTAX";
    }
    ll id = values[0];
    ll x = values[1];
    ll y = values[2];
    ll w = values[3];
    ll h = values[4];
    ll color = values[5];
    ll opacity = values[6];
    if (!valid_id(id)) {
        return "ERR DOMAIN";
    }
    if (!valid_geometry(x, y, w, h, color, opacity)) {
        return "ERR DOMAIN";
    }
    Shape *shape = get_shape(state.shapes, id);
    if (shape == nullptr) {
        return "ERR NOT_FOUND";
    }
    record_update(state, *shape);
    shape->x = x;
    shape->y = y;
    shape->w = w;
    shape->h = h;
    shape->color = color;
    shape->opacity = opacity;
    return "OK " + std::to_string(id);
}

std::string delete_shape(State &state, const std::vector<std::string> &args) {
    if (!require_count(args, 1)) {
        return "ERR SYNTAX";
    }
    ll id = 0;
    if (!parse_integer(args[0], id)) {
        return "ERR SYNTAX";
    }
    if (!valid_id(id)) {
        return "ERR DOMAIN";
    }
    int index = find_index(state.shapes, id);
    if (index < 0) {
        return "ERR NOT_FOUND";
    }
    std::size_t position = static_cast<std::size_t>(index);
    Shape before = state.shapes[position];
    record_delete(state, position, before);
    remove_at(state.shapes, position);
    return "OK " + std::to_string(id);
}
