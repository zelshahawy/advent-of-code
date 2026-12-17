#include <algorithm>
#include <optional>
#include <stdexcept>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <ranges>

int minimum_pattern(std::string pattern) {
	size_t n{pattern.size()};
	std::vector<std::optional<char>> slots(n, std::nullopt);

	for (size_t k{1}; k <= n; ++k) {
		bool found{true};
		for (auto [idx, c] : std::views::enumerate(pattern)) {
			const size_t slot_idx{idx % k};
			if (c != '?' && slots[slot_idx] && slots[slot_idx].value() != c) {
				found = false;
				break;
			}
			if (c != '?') slots[slot_idx] = c;
		}
		if (found) {
			return k;
		}
		std::ranges::fill(slots, std::nullopt);
	}
	throw std::runtime_error{"reached some weird pattern"};
}

int main() {
    std::ifstream file{"input.txt"};
    if (!file) {
        throw std::runtime_error{"Cannot open file"};
    }
    std::string barcode;
    for (std::string line; std::getline(file, line);) {
        barcode += line;
    }
    std::cout << minimum_pattern(barcode) << std::endl;
}
