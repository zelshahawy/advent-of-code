#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>

int main() {

  std::ifstream file{"input.txt"};
  if (!file)
    throw std::runtime_error{"Cannot open input.txt"};

  int distance{0};
  std::string roygbv{"roygbv"};
  size_t m{roygbv.size()};
  size_t n{};

  std::unordered_map<char, int> char_to_count{};
  for (std::string line; std::getline(file, line);) {
    std::istringstream row{line};
    std::string seq{};
    row >> seq;

    for (char &ch : seq) {
      char_to_count[ch]++;
    }
    n = seq.size();
  }

  size_t step{m};
  distance += char_to_count[roygbv[0]] * step--;

  for (size_t i{1}; i < m; i++) {
    size_t nxt_idx{m - i};
    long long cnt{char_to_count[roygbv[nxt_idx]]};
    if (cnt > 0) {
      distance += step;
      distance += (cnt - 1) * m;
      step = m - 1;
    } else {
      step--;
    }
  }

  std::cout << distance << '\n';
  return 0;
}
