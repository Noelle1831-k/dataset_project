#include "app.hpp"

namespace city {

City makeCity(int w, int h, long long budget, int tax) {
    City c;
    c.w = w;
    c.h = h;
    c.budget = budget;
    c.tax = tax;
    c.tick = 0;
    c.nextId = 1;
    c.totalRev = 0;
    c.totalUpk = 0;
    c.grid.assign(w * h, 0);
    return c;
}

int cellAt(const City &c, int x, int y) {
    if (x < 0 || y < 0 || x >= c.w || y >= c.h) {
        return -1;
    }
    return c.grid[y * c.w + x];
}

Building *findBuilding(City &c, int id) {
    for (int i = 0; i < static_cast<int>(c.buildings.size()); i = i + 1) {
        if (c.buildings[i].id == id) {
            return &c.buildings[i];
        }
    }
    return nullptr;
}

const Building *findBuilding(const City &c, int id) {
    for (int i = 0; i < static_cast<int>(c.buildings.size()); i = i + 1) {
        if (c.buildings[i].id == id) {
            return &c.buildings[i];
        }
    }
    return nullptr;
}

bool placeBuilding(City &c, int type, int x, int y, int level) {
    if (static_cast<int>(c.buildings.size()) >= MAX_BUILDINGS) {
        return false;
    }
    Building item;
    item.id = c.nextId;
    item.type = type;
    item.x = x;
    item.y = y;
    item.level = level;
    c.nextId = c.nextId + 1;
    c.buildings.push_back(item);
    c.grid[y * c.w + x] = item.id;
    return true;
}

bool removeBuilding(City &c, int id) {
    for (int i = 0; i < static_cast<int>(c.buildings.size()); i = i + 1) {
        if (c.buildings[i].id == id) {
            c.grid[c.buildings[i].y * c.w + c.buildings[i].x] = 0;
            c.buildings.erase(c.buildings.begin() + i);
            return true;
        }
    }
    return false;
}

City cloneCity(const City &c) {
    City copy = c;
    return copy;
}

void restoreCity(City &c, const City &snapshot) {
    c = snapshot;
}

int neighbourStep(const City &c, vector<int> &dist, vector<int> &queue, int idx, int step) {
    if (dist[idx] >= 0) {
        return 0;
    }
    if (c.grid[idx] != 0) {
        return 0;
    }
    dist[idx] = step;
    queue.push_back(idx);
    return 1;
}

vector<int> roadDistances(const City &c) {
    int total = c.w * c.h;
    vector<int> dist(total, -1);
    vector<int> queue;
    for (int i = 0; i < static_cast<int>(c.buildings.size()); i = i + 1) {
        if (c.buildings[i].type == TYPE_ROAD) {
            int idx = c.buildings[i].y * c.w + c.buildings[i].x;
            dist[idx] = 0;
            queue.push_back(idx);
        }
    }
    int head = 0;
    while (head < static_cast<int>(queue.size())) {
        int cur = queue[head];
        head = head + 1;
        int cx = cur % c.w;
        int cy = cur / c.w;
        int step = dist[cur] + 1;
        if (cx > 0) {
            neighbourStep(c, dist, queue, cur - 1, step);
        }
        if (cx + 1 < c.w) {
            neighbourStep(c, dist, queue, cur + 1, step);
        }
        if (cy > 0) {
            neighbourStep(c, dist, queue, cur - c.w, step);
        }
        if (cy + 1 < c.h) {
            neighbourStep(c, dist, queue, cur + c.w, step);
        }
    }
    return dist;
}

int buildingDistance(const City &c, const vector<int> &dist, const Building &b) {
    if (b.type == TYPE_ROAD) {
        return 0;
    }
    int best = -1;
    int offsets[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    for (int k = 0; k < 4; k = k + 1) {
        int nx = b.x + offsets[k][0];
        int ny = b.y + offsets[k][1];
        if (nx < 0 || ny < 0 || nx >= c.w || ny >= c.h) {
            continue;
        }
        int value = dist[ny * c.w + nx];
        if (value < 0) {
            continue;
        }
        if (best < 0 || value < best) {
            best = value;
        }
    }
    if (best < 0) {
        return -1;
    }
    return best + 1;
}

}  // namespace city
