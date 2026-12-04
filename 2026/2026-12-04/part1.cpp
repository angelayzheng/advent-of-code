#include <fstream>
#include <iostream>
#include <string>

int get_num_instructions(std::string s)
{
  bool worked = true;
  std::string pattern = s.substr(0, 1);

  for (size_t i = 1; i < s.size(); ++i)
  {
    worked = true;
    pattern = s.substr(0, i);

    for (size_t j = i; j < s.size(); ++j)
    {
      int n = j % i;

      if (pattern[n] == '?')
      {
        pattern[n] = s[j];
      }

      if (s[j] != '?' && s[j] != pattern[n])
      {
        worked = false;
      }
    }

    if (worked)
    {
      return i;
    }
  }

  return s.size();
}

int main()
{
  std::ifstream file("input.txt");

  if (!file.is_open())
  {
    std::cerr << "Error: Could not open file.\n";
    return 1;
  }

  int num_instructions = 0;
  std::string currentLine;

  while (std::getline(file, currentLine))
  {
    num_instructions += get_num_instructions(currentLine);
    // std::cout << temp << "\n";
  }

  std::cout << num_instructions << "\n";

  return 0;
}