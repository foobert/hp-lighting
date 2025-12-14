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

enum action_type { action_type_hsv, action_type_state };

typedef struct _action {
  action_value value;
  action_type type;
} action;

int states[] = { 0, 0, 0 };
int ticks[] = { 0, 0, 0 };

void eval_action(action a) {
  switch (a.type) {
    case action_type_hsv:
      {
      action_hsv hsv = a.value.hsv;
      // modify hsv.pixel hsv value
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

  std::cout << "constant" << std::endl;
  return { .c = constant, .value = std::stoi(token) };
}

std::vector<op> parse(std::string command) {
  // s1 0 = t1 100 >= &
  std::vector<op> ops;
  size_t pos = 0;
  std::string token;
  while ((pos = command.find(" ")) != std::string::npos) {
    token = command.substr(0, pos);
    std::cout << "token: " << token << std::endl;
    ops.push_back(parse_op(token));
    command.erase(0, pos + 1);
  }
  if (command.size() > 0) {
    std::cout << "token: " << command << std::endl;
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

int main(int argc, char **argv) {
  UNITY_BEGIN();
  RUN_TEST(test_parser_foo);
  RUN_TEST(test_eval);
  RUN_TEST(test_parse_and_eval);
  UNITY_END();
  return 0;
}
