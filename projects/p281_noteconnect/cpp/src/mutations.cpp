#include "app.hpp"

std::string add_note(Store &store, History &history, int id, const std::string &title,
                     const std::string &tag, int score) {
    if (store.find(id) != 0) {
        return "ERR EXISTS";
    }
    if (!store.add_note(id, title, tag, score)) {
        return "ERR FULL";
    }
    history.push(Action("ADD", id));
    return "OK ADD " + std::to_string(id);
}

std::string update_note(Store &store, History &history, int id, const std::string &title,
                        const std::string &tag, int score) {
    Note *note = store.find(id);
    if (note == 0) {
        return "ERR NOT_FOUND";
    }
    history.push(Action("UPDATE", id, note->title, note->tag, note->score));
    note->title = title;
    note->tag = tag;
    note->score = score;
    return "OK UPDATE " + std::to_string(id);
}

std::string delete_note(Store &store, History &history, int id) {
    Note *note = store.find(id);
    if (note == 0) {
        return "ERR NOT_FOUND";
    }
    std::string title = note->title;
    std::string tag = note->tag;
    int score = note->score;
    std::vector<int> removed = store.remove_note(id);
    Action action("DELETE", id, title, tag, score);
    action.neighbors = removed;
    history.push(action);
    return "OK DELETE " + std::to_string(id) + " " + std::to_string(static_cast<int>(removed.size()));
}

std::string link_notes(Store &store, History &history, int first, int second) {
    if (store.find(first) == 0 || store.find(second) == 0) {
        return "ERR NOT_FOUND";
    }
    if (first == second) {
        return "ERR SELF";
    }
    if (store.has_link(first, second)) {
        return "ERR LINK_EXISTS";
    }
    if (!store.add_link(first, second)) {
        return "ERR FULL";
    }
    history.push(Action("LINK", 0, "", "", 0, first, second));
    return "OK LINK " + std::to_string(first) + " " + std::to_string(second);
}

std::string unlink_notes(Store &store, History &history, int first, int second) {
    if (store.find(first) == 0 || store.find(second) == 0) {
        return "ERR NOT_FOUND";
    }
    if (first == second) {
        return "ERR SELF";
    }
    if (!store.has_link(first, second)) {
        return "ERR NO_LINK";
    }
    if (!store.remove_link(first, second)) {
        return "ERR NO_LINK";
    }
    history.push(Action("UNLINK", 0, "", "", 0, first, second));
    return "OK UNLINK " + std::to_string(first) + " " + std::to_string(second);
}

std::string undo(Store &store, History &history) {
    Action action("NONE");
    if (!history.pop(action)) {
        return "ERR EMPTY_HISTORY";
    }
    if (action.kind == "ADD") {
        store.remove_note(action.id);
        return "OK UNDO ADD " + std::to_string(action.id);
    }
    if (action.kind == "UPDATE") {
        Note *note = store.find(action.id);
        if (note != 0) {
            note->title = action.title;
            note->tag = action.tag;
            note->score = action.score;
        }
        return "OK UNDO UPDATE " + std::to_string(action.id);
    }
    if (action.kind == "DELETE") {
        store.add_note(action.id, action.title, action.tag, action.score);
        for (size_t index = 0; index < action.neighbors.size(); index += 1) {
            store.add_link(action.id, action.neighbors[index]);
        }
        return "OK UNDO DELETE " + std::to_string(action.id);
    }
    if (action.kind == "LINK") {
        store.remove_link(action.a, action.b);
        return "OK UNDO LINK " + std::to_string(action.a) + " " + std::to_string(action.b);
    }
    store.add_link(action.a, action.b);
    return "OK UNDO UNLINK " + std::to_string(action.a) + " " + std::to_string(action.b);
}
