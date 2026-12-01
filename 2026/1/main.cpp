#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

constexpr const char *input_file = "input";

int main() {
  std::cout << "input file: " << input_file << "\n";

  std::fstream file(input_file, std::ios::in);
  if (!file.is_open()) {
    std::cerr << "Error: Could not open file " << input_file << std::endl;
    return 1;
  }
  std::vector<uint16_t> numbers(1000,
                                0); // i know the input value dont exeds 999
  std::string line;
  while (std::getline(file, line)) {
    uint16_t n = std::stoul(line);
    std::cout << n << " ";
    numbers[n]++;
  }
  std::array<uint16_t, 3> most_common;
  std::memset(most_common.data(), 0, sizeof(most_common));

  for (int i = 0; i < numbers.size(); i++) {
    uint16_t v = numbers[i];
    if (v > numbers[most_common[2]]) {
      if (v > numbers[most_common[1]]) {
        most_common[2] = most_common[1];
        if (v > numbers[most_common[0]]) {
          most_common[1] = most_common[0];
          most_common[0] = i;
        } else {
          most_common[1] = i;
        }
      } else {
        most_common[2] = i;
      }
    }
  }

  std::cout << "most common: " << most_common[0] << ", " << most_common[1]
            << ", " << most_common[2] << std::endl;

  std::cout << "result: " << most_common[0] * most_common[1] * most_common[2]
            << std::endl;
  return 0;
}
