#include "app.h"

void query_note(Store *store, int id) {
    Note *note = store_find(store, id);
    if (note == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    printf("NOTE %d %s %s %d %d\n", note->id, note->title, note->tag,
           note->score, note->degree);
    printf("NBRS %d", note->degree);
    int index = 0;
    while (index < note->degree) {
        printf(" %d", note->nbrs[index]);
        index += 1;
    }
    printf("\n");
}

void query_list(Store *store, const char *tag) {
    Note *matches[MAX_NOTES];
    int count = 0;
    int index = 0;
    while (index < store->note_count) {
        Note *note = &store->notes[index];
        if (strcmp(tag, "*") == 0 || strcmp(note->tag, tag) == 0) {
            matches[count] = note;
            count += 1;
        }
        index += 1;
    }
    sort_notes(matches, count);
    printf("LIST %d\n", count);
    index = 0;
    while (index < count) {
        Note *note = matches[index];
        printf("ITEM %d %s %s %d %d\n", note->id, note->title, note->tag,
               note->score, note->degree);
        index += 1;
    }
}

void query_rank(Store *store, int limit) {
    Note *all[MAX_NOTES];
    Note *chosen[MAX_NOTES];
    int index = 0;
    while (index < store->note_count) {
        all[index] = &store->notes[index];
        index += 1;
    }
    int count = top_k(all, store->note_count, limit, chosen);
    printf("RANK %d\n", count);
    index = 0;
    while (index < count) {
        Note *note = chosen[index];
        printf("ITEM %d %s %s %d %d\n", note->id, note->title, note->tag,
               note->score, note->degree);
        index += 1;
    }
}

void query_path(Store *store, int first, int second) {
    Note *origin = store_find(store, first);
    Note *target = store_find(store, second);
    if (origin == NULL || target == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    if (first == second) {
        printf("PATH 0 1 %d\n", first);
        return;
    }
    int start_slot = (int)(origin - store->notes);
    int target_slot = (int)(target - store->notes);
    int previous[MAX_NOTES];
    bool seen[MAX_NOTES];
    int queue[MAX_NOTES];
    int index = 0;
    while (index < store->note_count) {
        previous[index] = -1;
        seen[index] = false;
        index += 1;
    }
    int head = 0;
    int tail = 1;
    queue[0] = start_slot;
    seen[start_slot] = true;
    bool found = false;
    while (head < tail && !found) {
        int slot = queue[head];
        head += 1;
        Note *node = &store->notes[slot];
        int cursor = 0;
        while (cursor < node->degree) {
            Note *neighbor = store_find(store, node->nbrs[cursor]);
            if (neighbor != NULL) {
                int next_slot = (int)(neighbor - store->notes);
                if (!seen[next_slot]) {
                    seen[next_slot] = true;
                    previous[next_slot] = slot;
                    if (neighbor->id == second) {
                        found = true;
                        break;
                    }
                    queue[tail] = next_slot;
                    tail += 1;
                }
            }
            cursor += 1;
        }
    }
    if (!found) {
        printf("PATH -1 0\n");
        return;
    }
    int route[MAX_NOTES];
    int length = 0;
    int cursor_slot = target_slot;
    while (cursor_slot != -1) {
        route[length] = store->notes[cursor_slot].id;
        length += 1;
        if (cursor_slot == start_slot) {
            break;
        }
        cursor_slot = previous[cursor_slot];
    }
    int left = 0;
    int right = length - 1;
    while (left < right) {
        int temporary = route[left];
        route[left] = route[right];
        route[right] = temporary;
        left += 1;
        right -= 1;
    }
    printf("PATH %d %d", length - 1, length);
    index = 0;
    while (index < length) {
        printf(" %d", route[index]);
        index += 1;
    }
    printf("\n");
}

typedef struct Suggestion {
    int affinity;
    int slot;
} Suggestion;

void query_suggest(Store *store, int id, int limit) {
    Note *origin = store_find(store, id);
    if (origin == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    Suggestion candidates[MAX_NOTES];
    int count = 0;
    int index = 0;
    while (index < store->note_count) {
        Note *note = &store->notes[index];
        if (note->id != id && !store_has_link(store, id, note->id)) {
            int shared = 0;
            int left = 0;
            while (left < origin->degree) {
                int right = 0;
                while (right < note->degree) {
                    if (origin->nbrs[left] == note->nbrs[right]) {
                        shared += 1;
                    }
                    right += 1;
                }
                left += 1;
            }
            Suggestion *candidate = &candidates[count];
            candidate->affinity = shared * 3 +
                (strcmp(note->tag, origin->tag) == 0 ? 5 : 0);
            candidate->slot = index;
            count += 1;
        }
        index += 1;
    }
    index = 1;
    while (index < count) {
        Suggestion current = candidates[index];
        int cursor = index;
        while (cursor > 0) {
            Suggestion *before = &candidates[cursor - 1];
            if (before->affinity > current.affinity) {
                break;
            }
            if (before->affinity == current.affinity &&
                store->notes[before->slot].id < store->notes[current.slot].id) {
                break;
            }
            candidates[cursor] = *before;
            cursor -= 1;
        }
        candidates[cursor] = current;
        index += 1;
    }
    if (limit > count) {
        limit = count;
    }
    printf("SUGGEST %d\n", limit);
    index = 0;
    while (index < limit) {
        Note *note = &store->notes[candidates[index].slot];
        printf("SUGGEST-ITEM %d %s %s %d %d %d\n", note->id, note->title,
               note->tag, note->score, note->degree, candidates[index].affinity);
        index += 1;
    }
}

void query_stats(Store *store) {
    print_stats(store);
}
