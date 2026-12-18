#include <charconv>
#include <climits>
#include <fstream>
#include <iostream>
#include <queue>
#include <ranges>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

std::unordered_map<int, std::vector<int>>
parse_graph(const std::string &file_name) {
  std::ifstream file(file_name);
  if (!file)
    throw std::runtime_error("could not open file");

  std::unordered_map<int, std::vector<int>> graph;
  for (std::string line; std::getline(file, line);) {
    auto dash = line.find('-');
    int node = std::stoi(line.substr(0, dash));
    for (auto part :
         std::string_view(line).substr(dash + 1) | std::views::split(',')) {
      int nbr{};
      std::from_chars(part.data(), part.data() + part.size(), nbr);
      graph[node].push_back(nbr);
      graph[nbr].push_back(node);
    }
  }
  return graph;
}

int furthest_node(std::unordered_map<int, std::vector<int>> &graph, int node) {
  std::queue<std::pair<int, int>> q{};
  q.emplace(node, 0);
  std::unordered_set<int> seen{};
  seen.insert(node);

  int max_dist{0};
  while (!q.empty()) {
    auto [curr, cost]{q.front()};
    max_dist = std::max(cost, max_dist);
    q.pop();

    for (auto &neighbor : graph.at(curr)) {
      if (seen.contains(neighbor))
        continue;
      seen.insert(neighbor);
      q.emplace(neighbor, cost + 1);
    }
  }
  return max_dist;
}

int main() {
  auto graph{parse_graph("input.txt")};
  int node{-1};
  int min_max_dist{INT_MAX};

  for (auto curr : std::views::keys(graph)) {
    int max{furthest_node(graph, curr)};
    if (max < min_max_dist) {
      min_max_dist = max;
      node = curr;
    }
  }

  std::cout << node;
}
