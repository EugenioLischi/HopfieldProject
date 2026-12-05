#include "matrix.hpp"
#include <numeric>

namespace M
{

  Matrix::Matrix() {}

  const std::vector<std::vector<double>> &Matrix::matrix_generator(
      const std::vector<std::vector<int>> &input)
  {

    if (input.size() == 0)
    {
      throw std::invalid_argument("Input patterns cannot be empty");
    }

    // Verifying  that all patterns have the same lenght
    std::size_t expected_size = input[0].size();
    for (const auto &pattern : input)
    {
      if (pattern.size() != expected_size)
      {
        throw std::invalid_argument("All patterns must have the same size");
      }
    }
    matrix.assign(expected_size, std::vector<double>(expected_size, 0.0)); // allows to have variable-dimensioned matrix

    for (std::size_t row{0}; row < matrix.size();
         ++row)
    {
      for (std::size_t col{0}; col < matrix[0].size(); ++col)
      {
        if (row == col) // setting null diagonal
        {
          matrix[row][col] = 0;
        }
        else
        {
          if (col > row)
          {

            matrix[row][col] = std::accumulate(
                input.begin(), input.end(), 0.0,
                [row, col](double sum, const std::vector<int> &pattern)
                {
                  return sum + static_cast<double>(pattern[row]) * pattern[col] / 4096.0; // Hebb's rule
                });                                                                       
          }
          else
          {
            matrix[row][col] = matrix[col][row]; // symmetrical matrix
          }
        }
      }
    }
    return matrix;
  }

}