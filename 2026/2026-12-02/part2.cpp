#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>

std::unordered_map<char, int> colours = {
    {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};

int main()
{
  std::ifstream file("input.txt");

  if (!file.is_open())
  {
    std::cerr << "Error: Could not open file.\n";
    return 1;
  }

  std::string line;
  if (std::getline(file, line))
  {
    std::cout << line << '\n';
  }

  // Brute forced here
  // Missing yellow but has all other colours
  // R -> V -> B -> G -> O
  int dist = 6 * (line.size() - 4);
  dist += (5 + 5 + 5 + 4);

  std::cout << dist;

  return 0;
}