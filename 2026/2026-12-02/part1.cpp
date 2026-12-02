#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>

std::unordered_map<char, int> colours = {
    {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};

int calculate_distance(char prev, char curr)
{
  size_t n = colours.size();

  if (prev == curr)
  {
    return n;
  }

  return (n + colours[curr] - colours[prev]) % n;
}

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

  int dist = colours[line[0]];

  for (size_t i = 0; i < line.size() - 1; ++i)
  {
    dist += calculate_distance(line[i], line[i + 1]);
  }

  std::cout << dist;

  return 0;
}