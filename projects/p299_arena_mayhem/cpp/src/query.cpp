#include "app.hpp"

#include <utility>

static const int QUERY_MAX_RADIUS = 64;

std::vector<std::string> doQuery(Arena &arena, const std::vector<std::string> &args) {
    if (args.empty()) {
        throw CmdError{"SYNTAX"};
    }
    std::string kind = args[0];
    std::vector<std::string> out;
    if (kind == "FIGHTER") {
        requireArity(args, 2);
        std::string fid = parseId(args[1]);
        Fighter *f = arena.find(fid);
        if (f == nullptr) {
            throw CmdError{"ID"};
        }
        int alive = f->alive ? 1 : 0;
        out.push_back("OK FIGHTER " + fid + " " + std::to_string(f->x) + " " + std::to_string(f->y)
                      + " " + std::to_string(f->hp) + " " + std::to_string(f->armor) + " "
                      + f->weapon + " " + std::to_string(alive) + " " + std::to_string(f->kills));
        return out;
    }
    if (kind == "CELL") {
        requireArity(args, 3);
        int x = parseIntStrict(args[1]);
        int y = parseIntStrict(args[2]);
        if (x < 0 || y < 0 || x >= arena.width || y >= arena.height) {
            throw CmdError{"RANGE"};
        }
        std::vector<std::string> ids;
        for (std::size_t i = 0; i < arena.fighters.size(); i += 1) {
            Fighter &f = arena.fighters[i];
            if (f.alive && f.x == x && f.y == y) {
                ids.push_back(f.id);
            }
        }
        std::sort(ids.begin(), ids.end());
        std::string line = "OK CELL " + std::to_string(x) + " " + std::to_string(y) + " " + std::to_string(ids.size());
        for (std::size_t i = 0; i < ids.size(); i += 1) {
            line += " " + ids[i];
        }
        out.push_back(line);
        return out;
    }
    if (kind == "ALIVE") {
        requireArity(args, 1);
        out.push_back("OK ALIVE " + std::to_string(arena.aliveCount()));
        return out;
    }
    if (kind == "RANGE") {
        requireArity(args, 4);
        int x = parseIntStrict(args[1]);
        int y = parseIntStrict(args[2]);
        int radius = parseUint(args[3]);
        if (x < 0 || y < 0 || x >= arena.width || y >= arena.height) {
            throw CmdError{"RANGE"};
        }
        if (radius > QUERY_MAX_RADIUS) {
            throw CmdError{"ARG"};
        }
        std::vector<std::pair<int, std::string> > rows;
        for (std::size_t i = 0; i < arena.fighters.size(); i += 1) {
            Fighter &f = arena.fighters[i];
            if (!f.alive) {
                continue;
            }
            int dist = manhattan(f.x, f.y, x, y);
            if (dist <= radius) {
                rows.push_back(std::make_pair(dist, f.id));
            }
        }
        std::sort(rows.begin(), rows.end());
        std::string line = "OK RANGE " + std::to_string(rows.size());
        for (std::size_t i = 0; i < rows.size(); i += 1) {
            line += " " + rows[i].second + " " + std::to_string(rows[i].first);
        }
        out.push_back(line);
        return out;
    }
    if (kind == "WEAPON") {
        requireArity(args, 2);
        std::string name = args[1];
        if (!isWeaponName(name)) {
            throw CmdError{"ARG"};
        }
        std::vector<std::string> ids;
        for (std::size_t i = 0; i < arena.fighters.size(); i += 1) {
            Fighter &f = arena.fighters[i];
            if (f.alive && f.weapon == name) {
                ids.push_back(f.id);
            }
        }
        std::sort(ids.begin(), ids.end());
        std::string line = "OK WEAPON " + name + " " + std::to_string(ids.size());
        for (std::size_t i = 0; i < ids.size(); i += 1) {
            line += " " + ids[i];
        }
        out.push_back(line);
        return out;
    }
    if (kind == "TOP") {
        requireArity(args, 2);
        int limit = parseBounded(args[1], 1, 128);
        std::vector<const Fighter *> rows = topK(arena.fighters, limit);
        std::string line = "OK TOP " + std::to_string(rows.size());
        for (std::size_t i = 0; i < rows.size(); i += 1) {
            line += " " + rows[i]->id + " " + std::to_string(rows[i]->kills) + " " + std::to_string(rows[i]->hp);
        }
        out.push_back(line);
        return out;
    }
    throw CmdError{"CMD"};
}
