#define IKM_IMPLEMENTATION
#include "ikm.h"
#include "input.h"
#include <stdio.h>

typedef struct {
    union {
        int *items;
        int *n;
    };
    size_t capacity;
    size_t count;
} map;


typedef struct {
    unsigned short ind;
    unsigned short num;
} item_fat;

void shr_top(item_fat *buf, item_fat item) {
    if (item.num > buf[0].num) {
        buf[2] = buf[1];
        buf[1] = buf[0];
        buf[0] = item;
    } else if (item.num > buf[1].num) {
        buf[2] = buf[1];
        buf[1] = item;
    } else if (item.num > buf[2].num) {
        buf[2] = item;
    }
}

void shr_bot(item_fat *buf, item_fat item) {
    if (item.num == 0) return;
    if (item.num < buf[0].num) {
        buf[2] = buf[1];
        buf[1] = buf[0];
        buf[0] = item;
    } else if (item.num < buf[1].num) {
        buf[2] = buf[1];
        buf[1] = item;
    } else if (item.num < buf[2].num) {
        buf[2] = item;
    }
}

void get_min_max(map *buf, item_fat *top, item_fat *bot) {
    
    for (size_t i = 0; i < inputs_count; i++) {
        size_t ind = inputs[i];
        buf->n[ind]++;
    }

    for (size_t i = 0; i < buf->count; i++) {
        item_fat item = {i, buf->n[i]};
        shr_top(top, item);
        shr_bot(bot, item);
    }
}

int main(void) {
    int nums_mem[1000] = {0};
    map nums = {.items = nums_mem, .count = 1000, .capacity = 0};

    item_fat top[3] = {0};
    item_fat bot[3] = {0, 999, 0, 999};


    IKM_MEASURE(get_min_max(&nums, top, bot));
    printf("top: %d\n", top[0].ind * top[1].ind * top[2].ind);
    printf("bot: %d\n", bot[0].ind * bot[1].ind * bot[2].ind);

    return 0;
}
