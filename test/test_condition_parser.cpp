#include <vector>
#include <string>
#include <unity.h>
#include <iostream>

enum cmd { state, tick, constant, eq, lt, gt, cmp_and, cmp_or, nop };

typedef struct _op {
  cmd c;
  int value;
} op;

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

int states[] = { 0, 0, 0 };
int ticks[] = { 0, 0, 0 };
int deltas[3][3] = {
  { 0, 0, 0 },
  { 0, 0, 0 },
  { 0, 0, 0 }
};

void eval_action(action a) {
  switch (a.type) {
    case action_type_hsv:
      {
      action_hsv hsv = a.value.hsv;
      // modify hsv.pixel hsv value
      uint pixel = hsv.pixel;
      deltas[pixel][0] = hsv.delta_h;
      deltas[pixel][1] = hsv.delta_s;
      deltas[pixel][2] = hsv.delta_v;
      break;
      }
    case action_type_state:
      {
      action_state state = a.value.state;
      states[state.pixel] = state.next_state;
      ticks[state.pixel] = 0;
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

void eval_op(op o, std::vector<int> *stack) {
  int a, b;
  switch (o.c) {
    case state:
      stack->push_back(states[o.value]);
      break;
    case tick:
      stack->push_back(ticks[o.value]);
      break;
    case constant:
      stack->push_back(o.value);
      break;
    case lt:
      b = stack->back();
      stack->pop_back();
      a = stack->back();
      stack->pop_back();
      stack->push_back(a <= b ? 1 : 0);
      break;
    case gt:
      b = stack->back();
      stack->pop_back();
      a = stack->back();
      stack->pop_back();
      stack->push_back(a >= b ? 1 : 0);
      break;
    case eq:
      a = stack->back();
      stack->pop_back();
      b = stack->back();
      stack->pop_back();
      stack->push_back(a == b ? 1 : 0);
      break;
    case cmp_or:
      a = stack->back();
      stack->pop_back();
      b = stack->back();
      stack->pop_back();
      stack->push_back(a && b ? 1 : 0);
      break;
    case cmp_and:
      a = stack->back();
      stack->pop_back();
      b = stack->back();
      stack->pop_back();
      stack->push_back(a || b ? 1 : 0);
      break;
  }
}

int eval(std::vector<op> ops) {
  std::vector<int> stack;
  stack.reserve(ops.size());
  for (const op& o : ops) {
    eval_op(o, &stack);
  }
  if (stack.size() == 0) {
    return 0;
  } else {
    return stack.back();
  }
}

op parse_op(std::string& token) {
  if (token.size() == 0) {
    return { .c = nop, .value = 0 };
  }

  if (token == "&") {
    return { .c = cmp_and, .value = 0 };
  }

  if (token == "|") {
    return { .c = cmp_or, .value = 0 };
  }

  if (token == "==") {
    return { .c = eq, .value = 0 };
  }

  if (token == ">=") {
    return { .c = gt, .value = 0 };
  }

  if (token == "<=") {
    return { .c = lt, .value = 0 };
  }

  if (token.at(0) == 's') {
    token.erase(0, 1);
    return { .c = state, .value = std::stoi(token) };
  }

  if (token.at(0) == 't') {
    token.erase(0, 1);
    return { .c = tick, .value = std::stoi(token) };
  }

  // std::cout << "constant" << std::endl;
  return { .c = constant, .value = std::stoi(token) };
}

std::vector<op> parse(std::string command) {
  // s1 0 = t1 100 >= &
  std::vector<op> ops;
  size_t pos = 0;
  std::string token;
  while ((pos = command.find(" ")) != std::string::npos) {
    token = command.substr(0, pos);
    // std::cout << "token: " << token << std::endl;
    ops.push_back(parse_op(token));
    command.erase(0, pos + 1);
  }
  if (command.size() > 0) {
    // std::cout << "token: " << command << std::endl;
    ops.push_back(parse_op(command));
  }
  return ops;
}

void setUp() {
}

void tearDown() {
}

void test_parser_foo() {
  TEST_ASSERT_EQUAL(4, 2+2);
}

void test_eval() {
  std::vector<op> ops;
  ops.push_back(op { .c = constant, .value = 4 });
  ops.push_back(op { .c = constant, .value = 3 });
  ops.push_back(op { .c = gt, .value = 0 });
  int result = eval(ops);

  TEST_ASSERT_EQUAL(1, result);
}

void test_parse_and_eval() {
  std::string command = "4 3 >=";
  std::vector<op> ops = parse(command);
  int result = eval(ops);

  TEST_ASSERT_EQUAL(1, result);
}

void test_parse_action() {
  std::string command = "9: 1, 2, -1";
  action result = parse_action(command);

  TEST_ASSERT_EQUAL(action_type_hsv, result.type);
  TEST_ASSERT_EQUAL(1, result.value.hsv.delta_h);
  TEST_ASSERT_EQUAL(2, result.value.hsv.delta_s);
  TEST_ASSERT_EQUAL(-1, result.value.hsv.delta_v);
  TEST_ASSERT_EQUAL(9, result.value.hsv.pixel);
}

void test_parse_actions() {
  std::string command = "9: 1, 2, -1; 42 -> 11";
  std::vector<action> result = parse_actions(command);

  action a;

  a = result[0];
  TEST_ASSERT_EQUAL(action_type_hsv, a.type);
  TEST_ASSERT_EQUAL(1, a.value.hsv.delta_h);
  TEST_ASSERT_EQUAL(2, a.value.hsv.delta_s);
  TEST_ASSERT_EQUAL(-1, a.value.hsv.delta_v);
  TEST_ASSERT_EQUAL(9, a.value.hsv.pixel);

  a = result[1];
  TEST_ASSERT_EQUAL(action_type_state, a.type);
  TEST_ASSERT_EQUAL(11, a.value.state.next_state);
  TEST_ASSERT_EQUAL(42, a.value.state.pixel);
}

void test_parse_and_eval_actions() {
  std::string command = "2: 1, 2, -1; 1 -> 11";
  std::vector<action> result = parse_actions(command);

  ticks[1] = 42;

  eval_action(result[0]);
  eval_action(result[1]);

  TEST_ASSERT_EQUAL(11, states[1]);
  TEST_ASSERT_EQUAL(0, ticks[1]);

  TEST_ASSERT_EQUAL(1, deltas[2][0]);
  TEST_ASSERT_EQUAL(2, deltas[2][1]);
  TEST_ASSERT_EQUAL(-1, deltas[2][2]);
}

int main(int argc, char **argv) {
  UNITY_BEGIN();
  RUN_TEST(test_parser_foo);
  RUN_TEST(test_eval);
  RUN_TEST(test_parse_and_eval);
  RUN_TEST(test_parse_action);
  RUN_TEST(test_parse_actions);
  RUN_TEST(test_parse_and_eval_actions);
  UNITY_END();
  return 0;
}
