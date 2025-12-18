#include "action.h"

void eval_action(action a, env *e) {
  switch (a.type) {
    case action_type_hsv:
      {
      action_hsv hsv = a.value.hsv;
      // modify hsv.pixel hsv value
      uint pixel = hsv.pixel;
      e->deltas[pixel].h = hsv.delta_h;
      e->deltas[pixel].s = hsv.delta_s;
      e->deltas[pixel].v = hsv.delta_v;
      break;
      }
    case action_type_state:
      {
      action_state state = a.value.state;
      e->states[state.pixel] = state.next_state;
      e->ticks[state.pixel] = 0;
      break;
      }
  }
}

action parse_action(std::string& command) {
  // 1: 0, 0, -1; 1 -> 1
  size_t pos = command.find(":");
  if (pos != std::string::npos) {
    // hsv assignment
    uint pixel = std::stoi(command.substr(0, pos));
    command.erase(0, pos+1);
    pos = command.find(",");
    int delta_h = std::stoi(command.substr(0, pos));
    command.erase(0, pos+1);
    pos = command.find(",");
    int delta_s = std::stoi(command.substr(0, pos));
    command.erase(0, pos+1);
    pos = command.find(",");
    int delta_v = std::stoi(command.substr(0, pos));
    action_value v;
    v.hsv = action_hsv { .pixel = pixel, .delta_h = delta_h, .delta_s = delta_s, .delta_v = delta_v };
    action result;
    result.type = action_type_hsv;
    result.value = v;
    return result;
  } else {
    // no hsv assignment, assume state assignment
    pos = command.find("->");
    if (pos != std::string::npos) {
      // state assignment
      uint pixel = std::stoi(command.substr(0, pos-1));
      int next_state = std::stoi(command.substr(pos+2, command.size()-1));
      action_value v;
      v.state = action_state { .pixel = pixel, .next_state = next_state };
      action result;
      result.type = action_type_state;
      result.value = v;
      return result;
    }
  }
  action result;
  result.type = action_type_nop;
  return result;
}

std::vector<action> parse_actions(std::string& command) {
  std::vector<action> actions;
  size_t pos = 0;
  std::string token;
  while ((pos = command.find(";")) != std::string::npos) {
    token = command.substr(0, pos);
    // std::cout << "token: " << token << std::endl;
    actions.push_back(parse_action(token));
    command.erase(0, pos + 1);
  }
  if (command.size() > 0) {
    // std::cout << "token: " << command << std::endl;
    actions.push_back(parse_action(command));
  }
  return actions;
}
