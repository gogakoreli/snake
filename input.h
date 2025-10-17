#ifndef _input_h
#define _input_h


enum Direction {
    Error = -1,
    West = 0,
    North = 1,
    East = 2,
    South = 3
};

enum Command {
  TOGGLE_CHEATING = 0,
};

enum InputType {
  INPUT_DIRECTION,
  INPUT_COMMAND
};

struct Input {
  InputType type;
  union {
    Direction direction;
    Command cmd;
  };
};

void input_init(void);
void input_enter_off(void);
void input_enter_on(void);
Input get_input(void);

#endif