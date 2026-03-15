#include <assert.h>
#include <iostream>
#include <stack>
#include <string>
#include <vector>

typedef double value_t;

struct Element {
  union {
    value_t v = 0;
    char op;
  };
  bool is_op = false;

  Element(value_t v) : v(v), is_op(false) {}
  Element(char op) : op(op), is_op(true) {}
};

bool is_value_char(char ch) { return ch >= '0' && ch <= '9'; }

bool is_char_op(char ch) {
  return ch == '+' || ch == '-' || ch == '/' || ch == '*';
}

int precedence(char ch) {
  switch (ch) {
  case '+':
    return 1;
  case '-':
    return 1;
  case '*':
    return 2;
  case '/':
    return 2;
  }

  return 0;
}

bool is_string_value_start(const std::string &str, size_t ptr,
                           bool expect_value) {
  if (is_value_char(str[ptr]))
    return true;

  if (expect_value && (str[ptr] == '-' || str[ptr] == '+') &&
      is_value_char(str[ptr + 1]))
    return true;

  return false;
}

value_t binary_operation(value_t a, value_t b, char op) {
  switch (op) {
  case '+':
    return a + b;
  case '-':
    return a - b;
  case '*':
    return a * b;
  case '/':
    return a / b;
  }

  assert(false);
  return 0;
}

value_t eat_value(const std::string &str, size_t &ptr) {
  bool neg = str[ptr] == '-';
  value_t result = 0;

  if (neg)
    ptr++;

  int count = 0;

  for (int i = ptr; i < str.size() && is_value_char(str[i]); i++, count++)
    ;

  for (int i = 0; i < count; i++) {
    result = 10 * result + str[ptr + i] - '0';
  }

  // advance the pointer
  ptr += count;

  if (ptr < str.size() && str[ptr] == '.') {
    // receive the decimal portion
    ptr++;
    count = 0;

    for (int i = ptr; i < str.size() && is_value_char(str[i]); i++, count++)
      ;

    value_t decimal = 0, power = 10;

    for (int i = 0; i < count; i++) {
      decimal += (value_t)(str[ptr + i] - '0') / power;
      power *= 10;
    }

    result += decimal;

    ptr += count;
  }

  ptr--;

  result *= neg ? -1 : 1;

  return result;
}

std::vector<Element> reverse_polish(const std::string &in) {
  std::vector<Element> output;
  std::stack<char> ops;

  size_t size = in.size();

  bool expect_value = true;

  for (size_t i = 0; i < size; i++) {
    if (std::isspace(in[i]))
      continue;

    if (is_string_value_start(in, i, expect_value)) {
      value_t value = eat_value(in, i);
      output.push_back(Element(value));
      expect_value = false;
    } else if (is_char_op(in[i])) {
      while (!ops.empty() && ops.top() != '(' &&
             precedence(ops.top()) >= precedence(in[i])) {
        char top = ops.top();
        ops.pop();
        output.push_back(Element(top));
      }
      ops.push(in[i]);
      expect_value = true;
    } else if (in[i] == '(') {
      ops.push(in[i]);
      expect_value = true;
    } else if (in[i] == ')') {
      while (!ops.empty() && ops.top() != '(') {
        char top = ops.top();
        ops.pop();
        output.push_back(Element(top));
      }

      assert(!ops.empty()); // mismatched parens
      assert(ops.top() == '(');
      ops.pop();
      expect_value = false;
    }
  }

  while (!ops.empty()) {
    char top = ops.top();
    ops.pop();
    output.push_back(Element(top));
  }

  return output;
}

value_t evaluate(const std::string &in) {
  std::vector<Element> q = reverse_polish(in);
  std::stack<value_t> values;

  // Now we evaluate
  for (const Element &elem : q) {
    if (!elem.is_op) {
      values.push(elem.v);
    } else if (values.size() >= 2) {
      value_t b = values.top();
      values.pop();
      value_t a = values.top();
      values.pop();

      value_t result = binary_operation(a, b, elem.op);
      values.push(result);
    }
  }

  value_t result = values.top();

  return result;
}

int main(int argc, char **argv) {
  std::string line;

  if (argc > 1)
    for (int i = 1; i < argc; i++)
      line += argv[i];
  else
    std::getline(std::cin, line);

  std::cout << evaluate(line) << std::endl;

  return 0;
}
