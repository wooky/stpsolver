#include "logger.h"

#define COMBINE(a, b) a##b
#define CB(name) COMBINE(Circbuf_, name)

#define MAKE_CIRCBUF(T, name) \
  struct CB(name) \
  { \
    uint32_t size; \
    uint32_t push_idx; \
    uint32_t pop_idx; \
    T* elements[]; \
  }; \
  typedef struct CB(name) CB(name); \
  \
  [[nodiscard]] CB(name)* COMBINE(name, _circbuf_new)(uint32_t element_count) \
  { \
    CB(name) *circbuf = malloc(sizeof(CB(name)) + element_count * sizeof(T*)); \
    if (!circbuf) \
    { \
      LOG_ERROR("Circbuf allocation failure"); \
      return NULL; \
    } \
    circbuf->size = element_count; \
    circbuf->push_idx = 0; \
    circbuf->pop_idx = 0; \
    return circbuf; \
  } \
  \
  void COMBINE(name, _circbuf_cleanup)(CB(name)** circbuf) \
  { \
    free(*circbuf); \
  } \
  \
  [[nodiscard]] bool COMBINE(name, _circbuf_push)(CB(name)* circbuf, T* element) \
  { \
    uint32_t next_push_idx = (circbuf->push_idx + 1) % circbuf->size; \
    if (next_push_idx == circbuf->pop_idx) \
    { \
      return false; \
    } \
    circbuf->elements[circbuf->push_idx] = element; \
    circbuf->push_idx = next_push_idx; \
    return true; \
  } \
  \
  [[nodiscard]] T* COMBINE(name, _circbuf_pop)(CB(name)* circbuf) \
  { \
    if (circbuf->pop_idx == circbuf->push_idx) \
    { \
      return NULL; \
    } \
    T *element = circbuf->elements[circbuf->pop_idx]; \
    circbuf->pop_idx = (circbuf->pop_idx + 1) % circbuf->size; \
    return element; \
  }
