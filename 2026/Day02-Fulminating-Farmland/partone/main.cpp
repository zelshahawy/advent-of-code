#include <fstream>
#include <iostream>
#include <sstream>

int main() {

  std::ifstream file{"input.txt"};
  if (!file)
    throw std::runtime_error{"Cannot open input.txt"};

  int distance{0};
  std::string roygbv{"roygbv"};

  for (std::string line; std::getline(file, line);) {
    std::istringstream row{line};
    std::string seq{};
    row >> seq;

    // std::cout << seq;

    char prev_char = 'r';
    for (char &ch : seq) {
      int i = static_cast<int>(roygbv.find(prev_char));
      int j = static_cast<int>(roygbv.find(ch));
      int n = static_cast<int>(roygbv.size());
      distance += (j == i) ? n : (j - i + n) % n;
      prev_char = ch;
    }
  }
  std::cout << distance << '\n';
  return 0;
}
