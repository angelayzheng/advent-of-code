#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <unordered_set>

std::vector<std::string> split(const std::string &str, char delimiter)
{
  std::vector<std::string> tokens;
  std::stringstream ss(str);
  std::string token;

  while (std::getline(ss, token, delimiter))
  {
    tokens.push_back(token);
  }
  return tokens;
}

int decimal_to_oct(int curr_val)
{
  int octal = 0;
  int place_val = 1;

  while (curr_val != 0)
  {
    octal += (curr_val % 8) * place_val;
    curr_val /= 8;
    place_val *= 10;
  }

  return octal;
}

int calculate_result(int curr_val, std::string instruction)
{
  switch (instruction.size())
  {

  case 6:

    if (instruction == "[bksp]")
    {
      return curr_val / 10;
    }
    else
    {
      int old_digit = instruction[1] - '0';
      int new_digit = instruction[4] - '0';

      int new_num = 0;
      int place_val = 1;

      do
      {
        int digit = curr_val % 10;

        if (digit == old_digit)
        {
          new_num += new_digit * place_val;
        }
        else
        {
          new_num += digit * place_val;
        }

        curr_val /= 10;
        place_val *= 10;
      } while (curr_val != 0);

      return new_num;
    }

  case 5:
    return decimal_to_oct(curr_val);

  case 4:
    if (instruction[1] == '*')
    {
      return curr_val * (instruction[2] - '0');
    }
    else
    {
      return curr_val / (instruction[2] - '0');
    }

  default:
    return curr_val * 10 + (instruction[1] - '0');
  }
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

  std::vector<std::string> instructions = split(line, ' ');

  for (std::string s : instructions)
  {
    std::cout << s << " ";
  }
  std::cout << "\n";

  int total = 0;
  std::unordered_set<int> results;

  for (std::string i : instructions)
  {
    int curr1 = calculate_result(0, i);

    if (results.find(curr1) == results.end())
    {
      total += curr1;
      results.insert(curr1);
    }

    for (std::string j : instructions)
    {
      int curr2 = calculate_result(curr1, j);

      if (results.find(curr2) == results.end())
      {
        total += curr2;
        results.insert(curr2);
      }

      for (std::string k : instructions)
      {
        int curr3 = calculate_result(curr2, k);
        if (results.find(curr3) == results.end())
        {
          total += curr3;
          results.insert(curr3);
        }
      }
    }
  }

  int total2 = 0;
  for (int num : results)
  {
    total2 += num;
    std::cout << num << " ";
  }
  std::cout << '\n';
  std::cout << total2 << "\n";
  std::cout << total << "\n";
}
