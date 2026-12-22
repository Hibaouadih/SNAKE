#ifndef SNAKE_LIST_H
#define SNAKE_LIST_H

typedef struct SnakeSegment {
    int x;
    int y;
    struct SnakeSegment *next;
    struct SnakeSegment *prev;
} SnakeSegment;

typedef struct {
    SnakeSegment *head;
    SnakeSegment *tail;
    int length;
} SnakeList;

void snake_list_init(SnakeList *snake);
void snake_list_clear(SnakeList *snake);
int snake_list_push_head(SnakeList *snake, int x, int y);
void snake_list_pop_tail(SnakeList *snake);
int snake_list_contains(const SnakeList *snake, int x, int y);

#endif
