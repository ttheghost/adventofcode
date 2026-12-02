#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>

constexpr const char *input_file = "input";
constexpr std::array<uint8_t, 128> make_lookup() {
  std::array<uint8_t, 128> table{};
  table['r'] = 0;
  table['o'] = 1;
  table['y'] = 2;
  table['g'] = 3;
  table['b'] = 4;
  table['v'] = 5;
  return table;
}

constexpr auto char_to_index = make_lookup();

int main() {
  std::cout << "input file: " << input_file << "\n";

  std::fstream file(input_file, std::ios::in);
  if (!file.is_open()) {
    std::cerr << "Error: Could not open file " << input_file << std::endl;
    return 1;
  }

  size_t total_distance = 0;
  char c;
  char current_pos = 'r';
  while (file.get(c)) {
    if (c == '\n' || c == '\r' || c == ' ') {
      continue;
    }

    int dist = char_to_index[static_cast<unsigned char>(c)] -
               char_to_index[static_cast<unsigned char>(current_pos)];
    if (dist <= 0) {
      total_distance += 6;
    }
    total_distance += dist;
    current_pos = c;
  }

  std::cout << "the robot traveled: " << total_distance << "\n";
  return 0;
}
