#include "common.hpp"
using namespace std;
using namespace engine;

static bool allowedTitle(const string &text) {
    if (text.empty() || text.size() > 32) {
        return false;
    }
    for (char ch : text) {
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

string engine::parseTitle(const string &text) {
    if (!allowedTitle(text)) {
        throw CliError("BAD_ARG");
    }
    return text;
}

string engine::parseCategory(const string &text) {
    if (text != "WORK" && text != "PERSONAL" && text != "HEALTH" && text != "STUDY") {
        throw CliError("BAD_ARG");
    }
    return text;
}

string engine::parseStatus(const string &text) {
    if (text != "PENDING" && text != "PLANNED") {
        throw CliError("BAD_ARG");
    }
    return text;
}

Task engine::buildTask(const Fields &fields) {
    auto field = [&fields](const string &key) {
        auto found = fields.find(key);
        return found == fields.end() ? string() : found->second;
    };
    Task task;
    task.id = parseInt(field("id"), 1, 999999);
    task.title = parseTitle(field("title"));
    task.category = parseCategory(field("cat"));
    task.priority = parseInt(field("priority"), 0, 100);
    task.duration = parseInt(field("duration"), 1, 480);
    task.deadline = parseInt(field("deadline"), 0, 1440);
    return task;
}

Task engine::cloneTask(const Task &task) {
    Task copy;
    copy.id = task.id;
    copy.title = task.title;
    copy.category = task.category;
    copy.priority = task.priority;
    copy.duration = task.duration;
    copy.deadline = task.deadline;
    copy.status = task.status;
    copy.start = task.start;
    return copy;
}

UpdateValue engine::decodeUpdate(const string &key, const string &value) {
    UpdateValue decoded;
    if (key == "priority") {
        decoded.numeric = true;
        decoded.number = parseInt(value, 0, 100);
    } else if (key == "duration") {
        decoded.numeric = true;
        decoded.number = parseInt(value, 1, 480);
    } else if (key == "deadline") {
        decoded.numeric = true;
        decoded.number = parseInt(value, 0, 1440);
    } else if (key == "title") {
        decoded.text = parseTitle(value);
    } else if (key == "cat") {
        decoded.text = parseCategory(value);
    } else if (key == "status") {
        decoded.text = parseStatus(value);
    } else {
        throw CliError("BAD_ARG");
    }
    return decoded;
}

void engine::assignField(Task &task, const string &key, const UpdateValue &value) {
    if (key == "title") {
        task.title = value.text;
    } else if (key == "cat") {
        task.category = value.text;
    } else if (key == "status") {
        task.status = value.text;
        if (value.text == "PENDING") {
            task.start = -1;
        }
    } else if (key == "priority") {
        task.priority = value.number;
    } else if (key == "duration") {
        task.duration = value.number;
    } else if (key == "deadline") {
        task.deadline = value.number;
    } else {
        throw CliError("BAD_ARG");
    }
}
