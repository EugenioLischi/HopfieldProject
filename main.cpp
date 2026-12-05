#include <SFML/Graphics.hpp>
#include <algorithm>
#include <array>
#include <iostream>
#include <vector>

#include "convergence.hpp"
#include "matrix.hpp"
#include "tools.hpp"

bool is_in_patterns(const std::vector<int> &v,
                    const std::vector<std::vector<int>> &patterns)
{
  return std::find(patterns.begin(), patterns.end(), v) != patterns.end();
}

int main()
{

  M::Matrix m{};
  C::Convergence c{};

  std::vector<std::vector<int>> vetpat = S::black_white(S::vetnom);
  const std::vector<std::vector<double>> &finalmatrix =
      m.matrix_generator(vetpat);
  int i;
  std::cout << "Cosa vuoi vedere (1, 2, 3, 4)??" << '\n';
  std::cin >> i;
  if (i != 1 && i != 2 && i != 3 && i && i != 4)
  {
    throw std::runtime_error(
        "Errore: devi inserire un number tra 1, 2, 3 e 4!");
  }
  std::vector<int> chosenvector =
      vetpat[i - 1];
  std::vector<int> corruptedvector = S::corrupt(chosenvector);
  S::printBW(corruptedvector);

  const int max_iter = 5; // to avoid infinite loop
  int iter = 0;

  while (!is_in_patterns(corruptedvector, vetpat) && iter < max_iter)
  {
    corruptedvector = c.refresh(corruptedvector, finalmatrix);
    ++iter;
  }
  if (is_in_patterns(corruptedvector, vetpat))
  {
    if (iter == 1)
    {
      std::cout << "Il vettore è status riconosciuto come uno dei pattern "
                   "originali dopo "
                << iter << " iterazione " << '\n';
    }
    else
    {
      std::cout << "Il vettore è status riconosciuto come uno dei pattern "
                   "originali dopo "
                << iter << " iterazioni " << '\n';
    }
  }
  else
  {
    std::cout << "Il vettore NON è status riconosciuto (number max di "
                 "iterazioni raggiunto)."
              << '\n';
  };

  S::printBW(corruptedvector);

  return 0;
}
