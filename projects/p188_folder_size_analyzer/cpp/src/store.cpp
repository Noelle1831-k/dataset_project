#include "app.hpp"

State new_state() {
    State state;
    state.folders.reserve(MAX_FOLDERS);
    state.history.reserve(MAX_HISTORY);
    return state;
}

Folder *find_folder(State &state, int fid) {
    for (std::size_t i = 0; i < state.folders.size(); i += 1) {
        if (state.folders[i].id == fid) {
            return &state.folders[i];
        }
    }
    return nullptr;
}

int folder_index(State &state, int fid) {
    for (std::size_t i = 0; i < state.folders.size(); i += 1) {
        if (state.folders[i].id == fid) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

std::string folder_path(State &state, const Folder &folder) {
    std::vector<std::string> parts;
    parts.push_back(folder.name);
    int parent = folder.parent;
    int steps = 0;
    while (parent != 0 && steps <= MAX_DEPTH) {
        Folder *holder = find_folder(state, parent);
        if (holder == nullptr) {
            break;
        }
        parts.push_back(holder->name);
        parent = holder->parent;
        steps += 1;
    }
    std::string path = "";
    for (std::size_t i = parts.size(); i > 0; i -= 1) {
        path += "/";
        path += parts[i - 1];
    }
    return path;
}

int folder_depth(State &state, const Folder &folder) {
    int depth = 1;
    int parent = folder.parent;
    int steps = 0;
    while (parent != 0 && steps <= MAX_DEPTH) {
        Folder *holder = find_folder(state, parent);
        if (holder == nullptr) {
            break;
        }
        depth += 1;
        parent = holder->parent;
        steps += 1;
    }
    return depth;
}

Folder *path_exists(State &state, const std::string &path) {
    for (std::size_t i = 0; i < state.folders.size(); i += 1) {
        if (folder_path(state, state.folders[i]) == path) {
            return &state.folders[i];
        }
    }
    return nullptr;
}

int child_count(State &state, int fid) {
    int total = 0;
    for (std::size_t i = 0; i < state.folders.size(); i += 1) {
        if (state.folders[i].parent == fid) {
            total += 1;
        }
    }
    return total;
}

std::vector<Folder> descendant_rows(State &state, int fid) {
    std::vector<Folder> rows;
    std::vector<int> frontier;
    frontier.push_back(fid);
    std::size_t head = 0;
    while (head < frontier.size()) {
        int current = frontier[head];
        head += 1;
        for (std::size_t i = 0; i < state.folders.size(); i += 1) {
            if (state.folders[i].parent == current) {
                rows.push_back(state.folders[i]);
                frontier.push_back(state.folders[i].id);
            }
        }
    }
    return rows;
}

void insert_folder(State &state, const Folder &folder) {
    state.folders.push_back(folder);
}

void remove_folder(State &state, int fid) {
    int at = folder_index(state, fid);
    if (at >= 0) {
        state.folders.erase(state.folders.begin() + at);
    }
}
