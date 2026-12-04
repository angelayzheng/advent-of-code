#include <fstream>
#include <iostream>
#include <string>
#include <algorithm>
#include <vector>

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
  int m = static_cast<int>(lines.size());
  int n = static_cast<int>(lines[0].size());

  auto isTree = [&](int row, int col)
  {
    return row >= 0 && row < m && col >= 0 && col < n && lines[row][col] == '#';
  };

  for (int i = 0; i < m; ++i)
  {
    for (int j = 0; j < n; ++j)
    {
      if (isTree(i, j))
      {
        // Non rotated squares
        for (int x = 1; x < std::min(m - i, n - j); ++x)
        {
          if (isTree(i + x, j) && isTree(i, j + x) && isTree(i + x, j + x))
          {
            square_count++;
          }
        }

        // Rotated squares
        for (int x = -j; x < n - j; ++x)
        {
          if (x == 0)
          {
            continue;
          }

          for (int y = 1; y < m - i; ++y)
          {
            int row1 = i + y;
            int col1 = j + x;
            int row2 = i - x;
            int col2 = j + y;
            int row3 = i - x + y;
            int col3 = j + x + y;

            if (i <= row1 && i <= row2 && i <= row3 &&
                isTree(row1, col1) && isTree(row2, col2) && isTree(row3, col3))
            {
              square_count++;
            }
          }
        }
      }
    }
  }

  std::cout << square_count << "\n";

  return 0;
}