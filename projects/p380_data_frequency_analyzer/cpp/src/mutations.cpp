#include "app.hpp"

static void err(const char *code) {
    std::cout << "ERR " << code << std::endl;
}

void doNew(App &app, const std::string &name, int cap) {
    if (findDs(app, name) >= 0) {
        err("EXISTS");
        return;
    }
    int index = createDs(app, name, cap);
    if (index < 0) {
        err("LIMIT");
        return;
    }
    pushAction(app, ACT_NEW, index, 0, 0, cap);
    std::cout << "OK NEW " << name << " " << cap << std::endl;
}

void doAdd(App &app, const std::string &name, long long value) {
    int index = findDs(app, name);
    if (index < 0) {
        err("NOENT");
        return;
    }
    Dataset &ds = app.sets[index];
    if ((int)ds.values.size() >= ds.cap) {
        err("CAP");
        return;
    }
    int slot = (int)ds.values.size();
    ds.values.push_back(value);
    pushAction(app, ACT_ADD, index, slot, 0, value);
    std::cout << "OK ADD " << name << " " << ds.values.size() << std::endl;
}

void doDel(App &app, const std::string &name, long long value) {
    int index = findDs(app, name);
    if (index < 0) {
        err("NOENT");
        return;
    }
    Dataset &ds = app.sets[index];
    int slot = findFirst(ds, value);
    if (slot < 0) {
        err("NOVAL");
        return;
    }
    long long old = 0;
    removeAt(ds, slot, old);
    pushAction(app, ACT_DEL, index, slot, old, 0);
    std::cout << "OK DEL " << name << " " << ds.values.size() << std::endl;
}

void doSet(App &app, const std::string &name, int slot, long long value) {
    int index = findDs(app, name);
    if (index < 0) {
        err("NOENT");
        return;
    }
    Dataset &ds = app.sets[index];
    if (slot < 0 || slot >= (int)ds.values.size()) {
        err("IDX");
        return;
    }
    long long old = 0;
    setAt(ds, slot, value, old);
    pushAction(app, ACT_SET, index, slot, old, value);
    std::cout << "OK SET " << name << " " << slot << " " << value << std::endl;
}
