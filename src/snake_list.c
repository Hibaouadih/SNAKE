#include <stdlib.h>
#include "snake_list.h"

void snake_list_init(SnakeList *snake) {
    snake->head = NULL;
    snake->tail = NULL;
    snake->length = 0;
}

void snake_list_clear(SnakeList *snake) {
    SnakeSegment *part = snake->head;
    while (part) {
        SnakeSegment *next = part->next;
        free(part);
        part = next;
    }
    snake_list_init(snake);
}

int snake_list_push_head(SnakeList *snake, int x, int y) {
    SnakeSegment *part = malloc(sizeof(*part));
    if (!part) return 0;
    part->x = x;
    part->y = y;
    part->prev = NULL;
    part->next = snake->head;
    if (snake->head) snake->head->prev = part;
    else snake->tail = part;
    snake->head = part;
    snake->length++;
    return 1;
}

void snake_list_pop_tail(SnakeList *snake) {
    if (!snake->tail) return;
    SnakeSegment *old_tail = snake->tail;
    snake->tail = old_tail->prev;
    if (snake->tail) snake->tail->next = NULL;
    else snake->head = NULL;
    free(old_tail);
    snake->length--;
}

int snake_list_contains(const SnakeList *snake, int x, int y) {
    for (const SnakeSegment *part = snake->head; part; part = part->next)
        if (part->x == x && part->y == y) return 1;
    return 0;
}
