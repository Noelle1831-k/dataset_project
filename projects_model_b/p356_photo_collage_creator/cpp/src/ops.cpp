#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry) : registry_(registry) {}

Canvas &OperationEngine::create(const string &canvas_id, int width, int height, int background) {
    Canvas canvas = dom_canvas(canvas_id, width, height, background);
    return reg_add_canvas(registry_, std::move(canvas));
}

Placement &OperationEngine::place(const string &canvas_id, const string &image_id,
                                  int x, int y, int w, int h) {
    Canvas &canvas = reg_canvas(registry_, canvas_id);
    Placement placement = dom_placement(canvas, image_id, x, y, w, h);
    if (canvas.placements.find(image_id) != canvas.placements.end()) {
        throw EngineError("DUP");
    }
    jrn_record(canvas);
    return reg_add_image(canvas, std::move(placement));
}

pair<string, int> OperationEngine::adjust(const string &canvas_id, const string &image_id,
                                          const string &field, int value) {
    Canvas &canvas = reg_canvas(registry_, canvas_id);
    Placement &placement = reg_image(canvas, image_id);
    int x = placement.x;
    int y = placement.y;
    int w = placement.w;
    int h = placement.h;
    if (field == "rotation") {
        dom_rotation(value);
    } else if (field == "border") {
        if (value > MAX_BORDER) {
            throw EngineError("RANGE");
        }
    } else if (field == "x" || field == "y" || field == "w" || field == "h") {
        if (field == "x") {
            x = value;
        } else if (field == "y") {
            y = value;
        } else if (field == "w") {
            w = value;
        } else {
            h = value;
        }
        if (!dom_fits(canvas, x, y, w, h)) {
            throw EngineError("RANGE");
        }
    } else {
        throw EngineError("ARG");
    }
    jrn_record(canvas);
    if (field == "rotation") {
        placement.rotation = value;
    } else if (field == "border") {
        placement.border = value;
    } else if (field == "x") {
        placement.x = value;
    } else if (field == "y") {
        placement.y = value;
    } else if (field == "w") {
        placement.w = value;
    } else {
        placement.h = value;
    }
    return make_pair(field, value);
}

Placement OperationEngine::remove(const string &canvas_id, const string &image_id) {
    Canvas &canvas = reg_canvas(registry_, canvas_id);
    reg_image(canvas, image_id);
    jrn_record(canvas);
    return reg_drop_image(canvas, image_id);
}

int OperationEngine::rollback(const string &canvas_id, int steps) {
    Canvas &canvas = reg_canvas(registry_, canvas_id);
    return jrn_rollback(canvas, steps);
}

Registry &OperationEngine::repository() {
    return registry_;
}
