#include <fstream>
#include <iostream>
#include <istream>
#include <sstream>
#include <unordered_map>

int main() {

  std::ifstream file{"input.txt"};
  if (!file)
    throw std::runtime_error{"Cannot open input.txt"};

  std::pair<int, int> least_common{1000000, 0};
  std::pair<int, int> second_least{1000000, 0};
  std::pair<int, int> third_least{1000000, 0};

  std::unordered_map<int, int> word_to_count{};
  for (std::string line; std::getline(file, line);) {
    std::istringstream row{line};
    row >> std::ws;

    int score{};
    if (!(row >> score)) {
      break;
    }

    ++word_to_count[score];
  }

  for (const auto &[score, occurrences] : word_to_count) {
    if (occurrences < least_common.first) {
      third_least = second_least;
      second_least = least_common;
      least_common = {occurrences, score};
    } else if (occurrences < second_least.first) {
      third_least = second_least;
      second_least = {occurrences, score};
    } else if (occurrences < third_least.first) {
      third_least = {occurrences, score};
    }
  }

  std::cout << (least_common.second * second_least.second * third_least.second);
}
