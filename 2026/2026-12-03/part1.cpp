#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <algorithm>

int main()
{
  std::ifstream file("input.txt");

  if (!file.is_open())
  {
    std::cerr << "Error: Could not open file.\n";
    return 1;
  }

  std::vector<std::string> lines;
  std::string currentLine;

  while (std::getline(file, currentLine))
  {
    lines.push_back(currentLine);
  }

  int square_count = 0;
  size_t m = lines.size();
  size_t n = lines[0].size();

  for (size_t i = 0; i < m - 1; ++i)
  {
    for (size_t j = 0; j < n - 1; ++j)
    {
      if (lines[i][j] == '#')
      {
        for (size_t x = 1; x < std::min(m - i, n - j); ++x)
        {
          if (lines[i + x][j] == '#' && lines[i][j + x] == '#' && lines[i + x][j + x] == '#')
          {
            square_count++;
          }
        }
      }
    }
  }

  std::cout << square_count << "\n";

  return 0;
}