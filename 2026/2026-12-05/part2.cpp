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

void get_total(int curr_val, int &total, std::vector<std::string> &instructions, std::unordered_set<int> &results)
{
  for (std::string i : instructions)
  {
    int next_val = calculate_result(curr_val, i);

    if (next_val >= 0 && next_val <= 9999 && results.find(next_val) == results.end())
    {
      total += next_val;
      results.insert(next_val);

      get_total(next_val, total, instructions, results);
    }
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

  get_total(0, total, instructions, results);

  std::cout << total << "\n";
}
