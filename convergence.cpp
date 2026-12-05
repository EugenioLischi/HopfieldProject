#include "convergence.hpp"

#include "cmath"

namespace C
{

  std::vector<int> Convergence::refresh(std::vector<int> to_be_refreshed, const std::vector<std::vector<double>> &matrix)
  {
    size_t size = to_be_refreshed.size();

    if (matrix.size() != to_be_refreshed.size())
    {
      throw std::invalid_argument("Matrix size does not match vector size");
    }
    for (const auto &row : matrix)
    {
      if (row.size() != to_be_refreshed.size())
      {
        throw std::invalid_argument("Matrix is not square");
      }
    }

    for (size_t number = 0; number < size; ++number)
    {
      double sum = 0.0;

      for (size_t j = 0; j < size; ++j)
      {
        sum += (matrix[number][j] * to_be_refreshed[j]); // Hopfield's rule
      }

      if (sum > 0)
      {
        to_be_refreshed[number] = 1;
      }
      else if (sum == 0)
      {
        to_be_refreshed[number] = 0; // dealing with no-sign case
      }
      else
      {
        to_be_refreshed[number] = -1;
      }
    }

    return to_be_refreshed;
  }

  double Convergence::energy(const std::vector<int> &status, const std::vector<std::vector<double>> &matrix)
  {
    double E = 0.0;
    size_t size = status.size();

    //  Verifying matrix has rows = status.size
    if (matrix.size() != size)
    {
      throw std::invalid_argument("Matrix row size does not match status size");
    }

    //  Verifying matrix has columns = status.size
    for (const auto &row : matrix)
    {
      if (row.size() != size)
      {
        throw std::invalid_argument("Matrix is not square or inconsistent with status size");
      }
    }

    for (size_t i = 0; i < size; ++i)
    {
      for (size_t j = 0; j < size; ++j)
      {
        E += matrix[i][j] * status[i] * status[j];
      }
    }

    return -0.5 * E;
  }

}