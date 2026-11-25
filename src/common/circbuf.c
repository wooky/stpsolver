#include "circbuf.h"
#include <stdlib.h>

struct Circbuf {
  uint32_t size;
  uint32_t push_idx;
  uint32_t pop_idx;
  Tile* elements[];
};

Circbuf* circbuf_new(uint32_t element_count)
{
  Circbuf *circbuf = malloc(sizeof(Circbuf) + element_count * sizeof(Tile*));
  circbuf->size = element_count;
  circbuf->push_idx = 0;
  circbuf->pop_idx = 0;
  return circbuf;
}

void circbuf_free(Circbuf* circbuf)
{
  free(circbuf);
}

bool circbuf_push(Circbuf* circbuf, Tile* element)
{
  uint32_t next_push_idx = (circbuf->push_idx + 1) % circbuf->size;
  if (next_push_idx == circbuf->pop_idx)
  {
    return false;
  }
  circbuf->elements[circbuf->push_idx] = element;
  circbuf->push_idx = next_push_idx;
  return true;
}

Tile* circbuf_pop(Circbuf* circbuf)
{
  if (circbuf->pop_idx == circbuf->push_idx)
  {
    return NULL;
  }
  Tile *element = circbuf->elements[circbuf->pop_idx];
  circbuf->pop_idx = (circbuf->pop_idx + 1) % circbuf->size;
  return element;
}
