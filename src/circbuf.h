#pragma once

#include "board.h"

typedef struct Circbuf Circbuf;

Circbuf* circbuf_new(uint32_t element_count);
void circbuf_free(Circbuf* circbuf);
bool circbuf_push(Circbuf* circbuf, Tile* element);
Tile* circbuf_pop(Circbuf* circbuf);
