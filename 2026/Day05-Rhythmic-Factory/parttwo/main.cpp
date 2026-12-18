#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

namespace {
enum class Action { APPEND, MULTIPLY, DIVIDE, REPLACE, OCT, BS };
}

namespace {
struct Op {
  Action type;
  std::string a;
  std::string b;
};
} // namespace

static Op parseAction(std::string_view s) {
  if (s.size() < 3 || s.front() != '[' || s.back() != ']')
    throw std::runtime_error("Invalid action: " + std::string(s));
  s = s.substr(1, s.size() - 2); // strip [ ]

  if (s == "oct")
    return {Action::OCT, "", ""};
  if (s == "bksp")
    return {Action::BS, "", ""};
  if (s[0] == '*')
    return {Action::MULTIPLY, std::string(s.substr(1)), ""};
  if (s[0] == '/')
    return {Action::DIVIDE, std::string(s.substr(1)), ""};
  if (auto pos = s.find("->"); pos != std::string_view::npos)
    return {Action::REPLACE, std::string(s.substr(0, pos)),
            std::string(s.substr(pos + 2))};
  return {Action::APPEND, std::string(s), ""};
}

static std::string apply(const Op &op, const std::string &display) {
  switch (op.type) {
  case Action::APPEND:
    return display == "0" ? op.a : display + op.a;
  case Action::MULTIPLY:
    return std::to_string(std::stoll(display) * std::stoll(op.a));
  case Action::DIVIDE:
    return std::to_string(std::stoll(display) / std::stoll(op.a));
  case Action::REPLACE: {
    std::string result;
    for (size_t i = 0; i < display.size();) {
      if (display.compare(i, op.a.size(), op.a) == 0) {
        result += op.b;
        i += op.a.size();
      } else {
        result += display[i++];
      }
    }
    return result;
  }
  case Action::OCT: {
    long long n = std::stoll(display);
    if (n == 0)
      return "0";
    std::string result;
    for (; n > 0; n /= 8)
      result.insert(result.begin(), static_cast<char>('0' + n % 8));
    return result;
  }
  case Action::BS:
    return display.size() <= 1 ? "0" : display.substr(0, display.size() - 1);
  }
  throw std::logic_error("unreachable");
}

int main() {
  std::ifstream in("input.txt");
  if (!in)
    throw std::runtime_error("Could not open input.txt");

  std::vector<Op> ops;
  std::string token;
  while (in >> token)
    ops.push_back(parseAction(token));

  std::unordered_set<int> seen{};
  auto backtrack = [&](this auto &&self, const std::string &display) -> void {
    if (display.size() > 4)
      return;
    if (!seen.insert(std::stoll(display)).second)
      return;
    for (const auto &op : ops)
      self(apply(op, display));
  };
  backtrack("0");
  int sum{0};

  for (int v : seen)
    sum += v;
  std::cout << sum << std::endl;
}
