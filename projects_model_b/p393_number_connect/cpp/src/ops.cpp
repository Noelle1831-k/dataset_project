#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

static Result ok_words(const vector<string>& words) {
    string line;
    for (size_t index = 0; index < words.size(); ++index) {
        if (index > 0) {
            line += ' ';
        }
        line += words[index];
    }
    Result result;
    result.ok = true;
    result.lines.push_back(line);
    return result;
}

static Result failure(const char* code) {
    Result result;
    result.ok = false;
    result.lines.push_back(code);
    return result;
}

Result OperationEngine::do_init(i64 cap) {
    reg.reset(cap);
    journal.clear();
    return ok_words({ST_OK, "INIT", to_string(cap)});
}

Result OperationEngine::do_add(i64 tid, i64 num, i64 x, i64 y) {
    if (reg.find(tid) != nullptr) {
        return failure(ST_DUP);
    }
    if (reg.is_full()) {
        return failure(ST_FULL);
    }
    journal.record(reg.snapshot());
    Tile tile;
    tile.tid = tid;
    tile.num = num;
    tile.x = x;
    tile.y = y;
    reg.insert(tile);
    return ok_words({ST_OK, "ADD", to_string(tid)});
}

Result OperationEngine::do_link(i64 tid, i64 nid) {
    if (tid == nid) {
        return failure(ST_SELF);
    }
    Tile* head = reg.find(tid);
    Tile* next = reg.find(nid);
    if (head == nullptr || next == nullptr) {
        return failure(ST_NOT_FOUND);
    }
    if (next->path != 0) {
        return failure(ST_USED);
    }
    if (head->path != 0) {
        Path* chain = &reg.paths[static_cast<size_t>(head->path - 1)];
        if (chain->last().tid != tid) {
            return failure(ST_STATE);
        }
        if (!chain_ok(head->num, next->num)) {
            return failure(ST_CHAIN);
        }
        journal.record(reg.snapshot());
        extend_path(*chain, *next);
        next->path = head->path;
        reg.links += 1;
        return ok_words({ST_OK, "LINK", to_string(tid), to_string(chain->length()),
                         to_string(chain->score)});
    }
    journal.record(reg.snapshot());
    Path chain;
    chain.head = tid;
    chain.tiles.push_back(*head);
    extend_path(chain, *next);
    reg.paths.push_back(chain);
    head->path = static_cast<i64>(reg.paths.size());
    next->path = head->path;
    reg.links += 1;
    return ok_words({ST_OK, "LINK", to_string(tid), to_string(chain.length()),
                     to_string(chain.score)});
}

Result OperationEngine::do_undo(i64 count) {
    Snapshot snap;
    if (!journal.replay(count, snap)) {
        return failure(ST_EMPTY);
    }
    reg.restore(snap);
    return ok_words({ST_OK, "UNDO", to_string(count), to_string(journal.size())});
}

Result OperationEngine::do_inspect(i64 tid) {
    Tile* tile = reg.find(tid);
    if (tile == nullptr) {
        return failure(ST_NOT_FOUND);
    }
    Path* chain = reg.path_of(*tile);
    i64 pos = 0;
    i64 len = 0;
    if (chain != nullptr) {
        len = chain->length();
        for (size_t index = 0; index < chain->tiles.size(); ++index) {
            if (chain->tiles[index].tid == tid) {
                pos = static_cast<i64>(index) + 1;
                break;
            }
        }
    }
    return ok_words({"OK INSPECT", "id=" + to_string(tile->tid), "num=" + to_string(tile->num),
                     "x=" + to_string(tile->x), "y=" + to_string(tile->y),
                     "path=" + to_string(tile->path), "pos=" + to_string(pos),
                     "len=" + to_string(len)});
}

}  // namespace engine
