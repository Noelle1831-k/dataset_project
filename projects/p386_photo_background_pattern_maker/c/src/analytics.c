#include "app.h"

long long net_area(const App *app, const Layer *layer) {
    long long pattern = pattern_area(layer, app->w, app->h);
    Elem owned[MAX_ELEMS];
    int count = elems_for_layer(app, layer->id, owned, MAX_ELEMS);
    long long blocked = union_area(owned, count);
    long long value = pattern - blocked;
    if (value < 0) {
        return 0;
    }
    return value;
}

long long layer_score(const App *app, const Layer *layer) {
    return (net_area(app, layer) * layer->opacity) / 10000;
}

long long total_net(const App *app) {
    long long total = 0;
    for (int i = 0; i < app->layer_count; i++) {
        total += net_area(app, &app->layers[i]);
    }
    return total;
}

long long median_score(const App *app) {
    long long scores[MAX_LAYERS];
    int count = app->layer_count;
    for (int i = 0; i < count; i++) {
        scores[i] = layer_score(app, &app->layers[i]);
    }
    if (count == 0) {
        return 0;
    }
    for (int i = 1; i < count; i++) {
        long long key = scores[i];
        int j = i - 1;
        while (j >= 0 && scores[j] > key) {
            scores[j + 1] = scores[j];
            j--;
        }
        scores[j + 1] = key;
    }
    int mid = count / 2;
    if (count % 2 == 1) {
        return scores[mid];
    }
    return (scores[mid - 1] + scores[mid]) / 2;
}

long long hash_feed(long long h, long long value) {
    return (h * 131 + value) % HASH_MOD;
}

long long digest(const App *app) {
    long long h = 7;
    h = hash_feed(h, app->w);
    h = hash_feed(h, app->h);
    for (int i = 0; i < app->layer_count; i++) {
        const Layer *layer = &app->layers[i];
        h = hash_feed(h, layer->id);
        h = hash_feed(h, layer->style);
        h = hash_feed(h, layer->color);
        h = hash_feed(h, layer->size);
        h = hash_feed(h, layer->opacity);
        h = hash_feed(h, layer->repeat);
    }
    for (int i = 0; i < app->elem_count; i++) {
        const Elem *elem = &app->elems[i];
        h = hash_feed(h, elem->id);
        h = hash_feed(h, elem->layer);
        h = hash_feed(h, elem->x);
        h = hash_feed(h, elem->y);
        h = hash_feed(h, elem->w);
        h = hash_feed(h, elem->h);
    }
    return h;
}

void report_line(const App *app, char *out, size_t cap) {
    long long area = total_net(app);
    long long mean = 0;
    if (app->layer_count > 0) {
        mean = area / app->layer_count;
    }
    snprintf(out, cap, "REPORT w=%d h=%d layers=%d elems=%d area=%lld mean=%lld median=%lld maxw=%d styles=%d digest=%lld\n",
             app->w, app->h, app->layer_count, app->elem_count, area, mean,
             median_score(app), max_elem_width(app), style_count(app), digest(app));
}

void handle_report(const App *app, int argc, char **argv, char *out, size_t cap) {
    (void)argv;
    if (argc != 1) {
        snprintf(out, cap, "ERR SYNTAX\n");
        return;
    }
    if (!app->active) {
        snprintf(out, cap, "ERR STATE\n");
        return;
    }
    report_line(app, out, cap);
}
