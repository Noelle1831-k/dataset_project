#include "app.hpp"

std::string create_project(Store &store, const std::string &pid, int rows, int cols) {
    if (find_project(store, pid) != nullptr) {
        throw CommandError("EXISTS");
    }
    if (!has_project_capacity(store) ||
        static_cast<int>(store.history.size()) >= MAX_HISTORY) {
        throw CommandError("FULL");
    }
    history_record(store, "CREATE", pid, "", nullptr);
    Project project;
    project.id = pid;
    project.rows = rows;
    project.cols = cols;
    store.projects[pid] = project;
    return "OK CREATE " + pid + " " + std::to_string(rows) + " " + std::to_string(cols);
}

std::string add_clip(Store &store, const std::string &pid, const std::string &cid,
                     int cell, long long duration_ms, long long speed_bp) {
    const Project *project = find_project(store, pid);
    if (project == nullptr) {
        throw CommandError("NOT_FOUND");
    }
    if (find_clip(store, cid) != nullptr) {
        throw CommandError("EXISTS");
    }
    if (!has_clip_capacity(store) ||
        static_cast<int>(store.history.size()) >= MAX_HISTORY) {
        throw CommandError("FULL");
    }
    if (cell >= cell_count(*project)) {
        throw CommandError("RANGE");
    }
    if (cell_owner(store, pid, cell) != nullptr) {
        throw CommandError("OCCUPIED");
    }
    history_record(store, "ADD", pid, cid, nullptr);
    Clip clip;
    clip.id = cid;
    clip.project_id = pid;
    clip.cell = cell;
    clip.duration_ms = duration_ms;
    clip.speed_bp = speed_bp;
    store.clips[cid] = clip;
    return "OK ADD " + cid + " " + std::to_string(cell);
}

std::string move_clip(Store &store, const std::string &cid, int cell) {
    Clip *clip = find_clip(store, cid);
    if (clip == nullptr) {
        throw CommandError("NOT_FOUND");
    }
    const Project *project = find_project(store, clip->project_id);
    if (cell >= cell_count(*project)) {
        throw CommandError("RANGE");
    }
    Clip *owner = cell_owner(store, clip->project_id, cell);
    if (owner != nullptr && owner->id != cid) {
        throw CommandError("OCCUPIED");
    }
    if (static_cast<int>(store.history.size()) >= MAX_HISTORY) {
        throw CommandError("FULL");
    }
    history_record(store, "MOVE", clip->project_id, cid, clip);
    clip->cell = cell;
    return "OK MOVE " + cid + " " + std::to_string(cell);
}

std::string update_clip(Store &store, const std::string &cid,
                        long long duration_ms, long long speed_bp) {
    Clip *clip = find_clip(store, cid);
    if (clip == nullptr) {
        throw CommandError("NOT_FOUND");
    }
    if (static_cast<int>(store.history.size()) >= MAX_HISTORY) {
        throw CommandError("FULL");
    }
    history_record(store, "UPDATE", clip->project_id, cid, clip);
    clip->duration_ms = duration_ms;
    clip->speed_bp = speed_bp;
    return "OK UPDATE " + cid + " " + std::to_string(duration_ms) + " " +
           std::to_string(speed_bp);
}

std::string remove_clip(Store &store, const std::string &cid) {
    Clip *clip = find_clip(store, cid);
    if (clip == nullptr) {
        throw CommandError("NOT_FOUND");
    }
    if (static_cast<int>(store.history.size()) >= MAX_HISTORY) {
        throw CommandError("FULL");
    }
    history_record(store, "REMOVE", clip->project_id, cid, clip);
    store.clips.erase(cid);
    return "OK REMOVE " + cid;
}
