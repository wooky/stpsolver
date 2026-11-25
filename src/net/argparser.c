#include "argparser.h"
#include "board.h"
#include "logger.h"
#include <stdint.h>
#include <stdlib.h>

#define INVALID_SIZE UINT8_MAX

typedef enum {
  FSM_WIDTH,
  FSM_HEIGHT,
  FSM_BOARD,
  FSM_DONE,
  FSM_INVALID,
} Fsm;

typedef struct {
  Board *board;
  BoardParams params;
  uint16_t idx;
  uint16_t tile_count;
  uint16_t expected_tile_count;
  char token;
} State;

uint8_t _parse_size(uint8_t existing_size, char token, uint16_t idx)
{
  if (token == 0)
  {
    LOG_ERROR("Input ended before parsing size");
    return INVALID_SIZE;
  }
  if (token < '0' || token > '9')
  {
    LOG_ERROR("Unexpected non-digit in position %d: %c", idx, token);
    return INVALID_SIZE;
  }
  uint16_t new_size = (existing_size * 10) + (token - '0');
  if (new_size >= INVALID_SIZE)
  {
    LOG_ERROR("Size parameter is too big, max %d", INVALID_SIZE - 1);
    return INVALID_SIZE;
  }
  return (uint8_t) new_size;
}

bool _place_tile(Tile *tile, char token, uint16_t idx)
{
  uint8_t shape;
  if (token >= '0' && token <= '9')
  {
    shape = token - '0';
  }
  else if (token >= 'a' && token <= 'f') {
    shape = token - 'a' + 10;
  }
  else {
    LOG_ERROR("Unexpected shape token in position %d: %c", idx, token);
    return false;
  }

  tile->shape_directions = shape;
  return true;
}

Fsm _fsm_width(State* state)
{
    if (state->token == 'x')
    {
      LOG_DEBUG("Width is %d", state->params.width);
      if (state->params.width == 0)
      {
        LOG_ERROR("Width must be greater than 0");
        return FSM_INVALID;
      }
      return FSM_HEIGHT;
    }
    state->params.width = _parse_size(state->params.width, state->token, state->idx);
    if (state->params.width == INVALID_SIZE) {
      return FSM_INVALID;
    }
    return FSM_WIDTH;
}

Fsm _fsm_height(State* state)
{
  if (state->token == ':')
  {
    LOG_DEBUG("Height is %d", state->params.height);
    if (state->params.height == 0)
    {
      LOG_ERROR("Height must be greater than 0");
      return FSM_INVALID;
    }
    state->expected_tile_count = state->params.width * state->params.height;
    if (state->expected_tile_count == 1)
    {
      LOG_ERROR("Board area must be greater than 1");
      return FSM_INVALID;
    }
    state->board = malloc(sizeof(Board) + state->expected_tile_count * sizeof(Tile));
    if (!state->board)
    {
      LOG_ERROR("Board allocation failure");
      return FSM_INVALID;
    }
    state->board->params = state->params;
    return FSM_BOARD;
  }
  if (state->token == 'w') {
    state->params.is_wraparound = true;
  }
  else {
    state->params.height = _parse_size(state->params.height, state->token, state->idx);
    if (state->params.height == INVALID_SIZE)
    {
      return FSM_INVALID;
    }
  }
  return FSM_HEIGHT;
}

Fsm _fsm_board(State* state)
{
  if (state->token == 0)
  {
    if (state->tile_count != state->expected_tile_count)
    {
      LOG_ERROR("Expected %d tiles to be provided, actual %d", state->expected_tile_count, state->tile_count);
      goto error_cleanup;
    }
    return FSM_DONE;
  }
  if (state->tile_count == state->expected_tile_count) {
    LOG_ERROR("Expected %d tiles to be provided, more than that were provided", state->expected_tile_count);
    goto error_cleanup;
  }
  if (!_place_tile(&state->board->tiles[state->tile_count], state->token, state->idx)) {
    goto error_cleanup;
  }
  state->tile_count++;
  return FSM_BOARD;

error_cleanup:
  board_free(state->board);
  return FSM_INVALID;
}

Fsm (*fsm_jump_table[])(State*) = {
  _fsm_width,
  _fsm_height,
  _fsm_board,
};

Board* argparser_create_board(int argc, char** argv)
{
  if (argc != 2)
  {
    fprintf(stderr, "Usage: %s [game ID]\n", argv[0]);
    return NULL;
  }

  State state = {
    .params = {
      .width = 0,
      .height = 0,
      .is_wraparound = false,
    },
    .board = NULL,
    .tile_count = 0,
    .expected_tile_count = 0,
  };

  Fsm fsm = FSM_WIDTH;
  for (; ; state.idx++)
  {
    state.token = argv[1][state.idx];
    fsm = fsm_jump_table[fsm](&state);
    if (fsm == FSM_INVALID)
    {
      return NULL;
    }
    if (fsm == FSM_DONE)
    {
      return state.board;
    }
  }
}
