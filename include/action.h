#ifndef ACTION_H
#define ACTION_H

#include <vector>
#include <string>
#include "env.h"

typedef struct _action_hsv {
  uint pixel;
  int delta_h;
  int delta_s;
  int delta_v;
} action_hsv;

typedef struct _action_state {
  uint pixel;
  int next_state;
} action_state;

union action_value {
  action_hsv hsv;
  action_state state;
};

enum action_type { action_type_hsv, action_type_state, action_type_nop };

typedef struct _action {
  action_value value;
  action_type type;
} action;

// public
std::vector<action> parse_actions(std::string& command);
void eval_action(action a, env *e);

// private
action parse_action(std::string& command);

#endif
