template <template <typename...> typename ContainerType,
          template <typename...> typename StackType>
void Calculator<ContainerType, StackType>::infix_to_cont() {
  infix_cont.clear();
  int i = 0;
  bool expectOperand = true;

  while (i < infix.size()) {
    Token t;
    char c = infix[i];

    if (c == ' ') {
      ++i;
    } else if (c == '(') {
      t.type = TokenType::OPEN_BRACKET;
      t.data = "(";
      infix_cont.append(t);
      expectOperand = true;
      ++i;
    } else if (c == ')') {
      t.type = TokenType::CLOSE_BRACKET;
      t.data = ")";
      infix_cont.append(t);
      expectOperand = false;
      ++i;
    } else if ((c >= '0' && c <= '9') || c == '.') {
      const char *start = infix.c_str() + i;
      char *p = nullptr;
      t.val = strtod(start, &p);
      if (p == start) {
        throw "bad number";
      }
      t.type = TokenType::NUMBER;
      t.data = infix.substr(i, p - start);
      infix_cont.append(t);
      expectOperand = false;
      i += (p - start);
    } else if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^') {
      if (expectOperand && c == '+') {
        ++i;
        continue;
      }
      if (expectOperand && c == '-') {
        t.type = TokenType::OPERATION;
        t.data = "u-";
        infix_cont.append(t);
        ++i;
        continue;
      }

      t.type = TokenType::OPERATION;
      t.data = std::string(1, c);
      infix_cont.append(t);
      ++i;
    } else if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_') {
      std::string name;
      while (i < static_cast<int>(infix.size()) &&
             ((infix[i] >= 'a' && infix[i] <= 'z') ||
              (infix[i] >= 'A' && infix[i] <= 'Z') ||
              (infix[i] >= '0' && infix[i] <= '9') || infix[i] == '_')) {
        name += infix[i];
        ++i;
      }

      if (name == "sin") {
        t.type = TokenType::FUNC;
        t.data = "sin";
        infix_cont.append(t);
        expectOperand = true;

        int j = i;
        while (j < infix.size() && infix[j] == ' ')
          ++j;
        if (j >= infix.size() || infix[j] != '(') {
          throw std::string("sin requires (");
        }
      } else {
        auto it = var_values.find(name);
        if (it == var_values.end()) {
          throw std::string("unknown variable: ") + name;
        }

        t.type = TokenType::NUMBER;
        t.data = name;
        t.val = it->second;
        infix_cont.append(t);
        expectOperand = false;
      }
    } else {
      throw "bad character";
    }
  }
}

template <template <typename...> typename ContainerType,
          template <typename...> typename StackType>
void Calculator<ContainerType, StackType>::SetInfix(std::string expr) {
  infix = "(" + expr + ")";
  infix_to_cont();
  ToPostfix();
}

template <template <typename...> typename ContainerType,
          template <typename...> typename StackType>
double Calculator<ContainerType, StackType>::eval(std::string expr) {
  SetInfix(expr);
  return CalcPostfix();
}

template <template <typename...> typename ContainerType,
          template <typename...> typename StackType>
double Calculator<ContainerType, StackType>::Calc() {
  oper.clear();
  nums.clear();

  auto applyTop = [&]() {
    Token op = oper.pop();

    if (op.type == TokenType::FUNC) {
      if (nums.isEmpty()) {
        throw "not enough operands";
      }

      double a = nums.pop();

      if (op.data == "sin") {
        nums.push(std::sin(a));
      } else {
        throw "unknown function";
      }
      return;
    }

    if (op.data == "u-") {
      if (nums.isEmpty()) {
        throw "not enough operands";
      }

      double a = nums.pop();
      nums.push(-a);
      return;
    }

    if (nums.isEmpty()) {
      throw "not enough operands";
    }
    double op2 = nums.pop();

    if (nums.isEmpty()) {
      throw "not enough operands";
    }
    double op1 = nums.pop();

    double tmp = 0.0;

    if (op.data == "+") {
      tmp = op1 + op2;
    } else if (op.data == "-") {
      tmp = op1 - op2;
    } else if (op.data == "*") {
      tmp = op1 * op2;
    } else if (op.data == "/") {
      if (op2 == 0.0) {
        throw "division by zero";
      }
      tmp = op1 / op2;
    } else if (op.data == "^") {
      tmp = pow(op1, op2);
    } else {
      throw "unknown operation";
    }

    nums.push(tmp);
  };

  for (int i = 0; i < infix_cont.GetSize(); ++i) {
    if (infix_cont[i].type == TokenType::OPEN_BRACKET) {
      oper.push(infix_cont[i]);
    } else if (infix_cont[i].type == TokenType::FUNC) {
      oper.push(infix_cont[i]);
    } else if (infix_cont[i].type == TokenType::NUMBER) {
      nums.push(infix_cont[i].val);
    } else if (infix_cont[i].type == TokenType::CLOSE_BRACKET) {
      while (!oper.isEmpty() && oper.top().type != TokenType::OPEN_BRACKET) {
        applyTop();
      }

      if (oper.isEmpty()) {
        throw "unmatched )";
      }

      oper.pop();

      if (!oper.isEmpty() && oper.top().type == TokenType::FUNC) {
        applyTop();
      }
    } else if (infix_cont[i].type == TokenType::OPERATION) {
      while (!oper.isEmpty() && oper.top().type != TokenType::OPEN_BRACKET &&
             oper.top().type != TokenType::FUNC &&
             oper.top().Prior() >= infix_cont[i].Prior()) {
        applyTop();
      }

      oper.push(infix_cont[i]);
    }
  }

  if (nums.isEmpty()) {
    throw "not enough operands";
  }

  double res = nums.pop();

  if (!nums.isEmpty()) {
    throw "too much operands";
  }

  return res;
}

template <template <typename...> typename ContainerType,
          template <typename...> typename StackType>
void Calculator<ContainerType, StackType>::ToPostfix() {
  oper.clear();
  postfix_cont.clear();
  for (int i = 0; i < infix_cont.GetSize(); ++i) {
    if (infix_cont[i].type == TokenType::OPEN_BRACKET) {
      oper.push(infix_cont[i]);
    } else if (infix_cont[i].type == TokenType::NUMBER) {
      postfix_cont.append(infix_cont[i]);
    } else if (infix_cont[i].type == TokenType::CLOSE_BRACKET) {
      while (!oper.isEmpty() && oper.top().type != TokenType::OPEN_BRACKET) {
        postfix_cont.append(oper.pop());
      }
      if (oper.isEmpty()) {
        throw "unmatched )";
      }
      oper.pop();

      if (!oper.isEmpty() && oper.top().type == TokenType::FUNC) {
        postfix_cont.append(oper.pop());
      }
    } else if (infix_cont[i].type == TokenType::OPERATION) {
      while (!oper.isEmpty() && oper.top().type != TokenType::OPEN_BRACKET &&
             oper.top().type != TokenType::FUNC &&
             oper.top().Prior() >= infix_cont[i].Prior()) {
        postfix_cont.append(oper.pop());
      }
      oper.push(infix_cont[i]);
    } else if (infix_cont[i].type == TokenType::FUNC) {
      oper.push(infix_cont[i]);
    }
  }
  if (!oper.isEmpty()) {
    throw "too much brackets";
  }
}

template <template <typename...> typename ContainerType,
          template <typename...> typename StackType>
double Calculator<ContainerType, StackType>::CalcPostfix() {
  nums.clear();
  for (int i = 0; i < postfix_cont.GetSize(); ++i) {
    if (postfix_cont[i].type == TokenType::NUMBER) {
      nums.push(postfix_cont[i].val);
    } else if (postfix_cont[i].type == TokenType::FUNC) {
      if (nums.isEmpty()) {
        throw "not enough operands";
      }

      double a = nums.pop();

      if (postfix_cont[i].data == "sin") {
        nums.push(std::sin(a));
      } else {
        throw "unknown function";
      }
    } else if (postfix_cont[i].type == TokenType::OPERATION) {
      const std::string &op = postfix_cont[i].data;

      if (op == "u-") {
        if (nums.isEmpty())
          throw "not enough operands";

        double a = nums.pop();
        nums.push(-a);
        continue;
      }

      if (nums.isEmpty())
        throw "not enough operands";
      double a = nums.pop();

      if (nums.isEmpty())
        throw "not enough operands";
      double b = nums.pop();

      double res = 0;

      if (op == "+") {
        res = b + a;
      } else if (op == "-") {
        res = b - a;
      } else if (op == "*") {
        res = b * a;
      } else if (op == "/") {
        if (a == 0.0)
          throw "division by zero";
        res = b / a;
      } else if (op == "^") {
        res = pow(b, a);
      } else {
        throw "unknown operation";
      }

      nums.push(res);
    }
  }

  if (nums.isEmpty()) {
    throw "Wrong postfix form (too much opers)";
  }
  double res = nums.pop();
  if (!nums.isEmpty()) {
    throw "Wrong postfix form (too much nums)";
  }
  return res;
}

template <template <typename...> typename ContainerType,
          template <typename...> typename StackType>
void Calculator<ContainerType, StackType>::SetVar(const std::string &name,
                                                  double value) {
  if (name.empty()) {
    throw std::string("empty variable name");
  }
  var_values[name] = value;
}

template <template <typename...> typename ContainerType,
          template <typename...> typename StackType>
bool Calculator<ContainerType, StackType>::HasVar(
    const std::string &name) const {
  return var_values.find(name) != var_values.end();
}

template <template <typename...> typename ContainerType,
          template <typename...> typename StackType>
void Calculator<ContainerType, StackType>::ClearVars() {
  var_values.clear();
}
