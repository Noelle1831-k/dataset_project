#include "app.hpp"

using namespace std;

FileItem *FileStore::find(int id) {
    auto it = index.find(id);
    if (it == index.end()) {
        return nullptr;
    }
    return &files[it->second];
}

bool FileStore::insert(const FileItem &record) {
    if (index.find(record.id) != index.end()) {
        return false;
    }
    size_t slot = files.size();
    files.push_back(record);
    index[record.id] = slot;
    return true;
}

bool FileStore::remove(int id, FileItem &removed) {
    auto it = index.find(id);
    if (it == index.end()) {
        return false;
    }
    size_t slot = it->second;
    removed = files[slot];
    files[slot] = files.back();
    files.pop_back();
    index.erase(it);
    if (slot < files.size()) {
        index[files[slot].id] = slot;
    }
    return true;
}

bool FileStore::replace(const FileItem &record) {
    auto it = index.find(record.id);
    if (it == index.end()) {
        return false;
    }
    files[it->second] = record;
    return true;
}

const vector<FileItem> &FileStore::all() const {
    return files;
}

size_t FileStore::count() const {
    return files.size();
}

void FileStore::clear() {
    files.clear();
    index.clear();
}
