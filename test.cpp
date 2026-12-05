#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "convergence.hpp"
#include "matrix.hpp"
#include "tools.hpp"
#include <stdexcept>
#include <vector>

using namespace C;
using namespace M;
TEST_CASE("Matrix::matrix_generator")
{
    M::Matrix m;

    SUBCASE("Single pattern")
    {
        std::vector<std::vector<int>> patterns = {{1, -1}};
        const auto &mat = m.matrix_generator(patterns);
        CHECK(mat.size() == patterns[0].size()); // same size as the pattern
        CHECK(mat[0][0] == 0);                   // null diagonal
    }

    SUBCASE("Two opposite patterns")
    {
        std::vector<std::vector<int>> patterns = {
            {1, -1},
            {-1, 1}};
        const auto &mat = m.matrix_generator(patterns);
        CHECK(mat.size() == patterns[0].size());
        CHECK(mat[0][1] == doctest::Approx(mat[1][0]));
    }

    SUBCASE("Multiple patterns contribution")
    {
        std::vector<std::vector<int>> patterns = {
            {1, 1},
            {1, 1}};
        const auto &mat = m.matrix_generator(patterns);
        CHECK(mat.size() == patterns[0].size());
        CHECK(mat[0][1] != 0); // sum > 0
    }

    SUBCASE("Repeated identical patterns")
    {
        std::vector<std::vector<int>> patterns = {
            {1, -1},
            {1, -1}};
        const auto &mat = m.matrix_generator(patterns);
        CHECK(mat.size() == patterns[0].size());
        CHECK(mat[0][1] == doctest::Approx(mat[1][0]));
    }

    SUBCASE("Inconsistent pattern length throws invalid argument")
    {
        std::vector<std::vector<int>> bad_patterns = {
            {1, -1},
            {1}};
        CHECK_THROWS_AS(m.matrix_generator(bad_patterns), std::invalid_argument); // syntax is (expr, exception_type)
    }

    SUBCASE("Empty input throws invalid argument")
    {
        std::vector<std::vector<int>> empty_patterns;
        CHECK_THROWS_AS(m.matrix_generator(empty_patterns), std::invalid_argument);
    }
}
TEST_CASE("Convergence::refresh")
{
    Convergence conv;

    SUBCASE("Identity matrix leaves vector unchanged")
    {
        std::vector<int> v = {1, -1};
        std::vector<std::vector<double>> mat = {
            {1, 0},
            {0, 1}};

        auto res = conv.refresh(v, mat);
        CHECK(res == std::vector<int>({1, -1}));
    }

    SUBCASE("Positive sum → +1")
    {
        std::vector<int> v = {1, 1};
        std::vector<std::vector<double>> mat = {
            {0, 1},
            {1, 0}};
        auto res = conv.refresh(v, mat);

        CHECK(res == std::vector<int>({1, 1}));
    }

    SUBCASE("Negative sum → -1")
    {
        std::vector<int> v = {-1, -1};
        std::vector<std::vector<double>> mat = {
            {0, 1},
            {1, 0}};
        auto res = conv.refresh(v, mat);

        CHECK(res == std::vector<int>({-1, -1}));
    }

    SUBCASE("Matrix zeros → all become 0")
    {
        std::vector<int> v = {1, -1};
        std::vector<std::vector<double>> mat = {
            {0, 0},
            {0, 0}};
        auto res = conv.refresh(v, mat);
        CHECK(res == std::vector<int>({0, 0}));
    }

    SUBCASE("Dimension mismatch throws invalid argument")
    {
        std::vector<int> v = {1, -1};
        std::vector<std::vector<double>> mat = {
            {0, 1, 2},
            {3, 4, 5}};
        CHECK_THROWS_AS(conv.refresh(v, mat), std::invalid_argument);
    }
}

TEST_CASE("Convergence::energy")
{
    Convergence conv;

    SUBCASE("Zero status has zero energy")
    {
        std::vector<int> v = {0, 0, 0};
        std::vector<std::vector<double>> mat = {
            {0, 1, 1},
            {1, 0, 1},
            {1, 1, 0}};
        CHECK(conv.energy(v, mat) == doctest::Approx(0.0));
    }

    SUBCASE("2x2 case")
    {
        std::vector<int> v = {1, 1};
        std::vector<std::vector<double>> mat = {
            {0, 1},
            {1, 0}};
        // E = -0.5 * (W00*x0*x0 + W01*x0*x1 + W10*x1*x0 + W11*x1*x1)
        //   = -0.5 * (0*1*1 + 1*1*1 + 1*1*1 + 0*1*1) = -1
        CHECK(conv.energy(v, mat) == doctest::Approx(-1.0));
    }

    SUBCASE("Dimension mismatch throws invalid argument")
    {
        std::vector<int> v = {1, -1};
        std::vector<std::vector<double>> mat = {
            {0, 1, 2},
            {1, 0, 3},
            {2, 3, 0}};
        CHECK_THROWS_AS(conv.energy(v, mat), std::invalid_argument);
    }
}

TEST_CASE("Energy decreases or stays constant during convergence")
{
    Convergence conv;

    SUBCASE("Case 1:  2x2")
    {
        std::vector<std::vector<double>> mat = {
            {0, 1},
            {1, 0}};

        std::vector<int> state = {1, -1};
        double prevE = conv.energy(state, mat);

        for (int iter = 0; iter < 5; ++iter)
        {
            state = conv.refresh(state, mat);
            double newE = conv.energy(state, mat);
            CHECK(newE <= prevE);
            prevE = newE;
        }
    }

    SUBCASE("Case 2:  3x3 ")
    {
        std::vector<std::vector<double>> mat = {
            {0, 1, -1},
            {1, 0, 1},
            {-1, 1, 0}};

        std::vector<int> state = {1, -1, 1};
        double prevE = conv.energy(state, mat);

        for (int iter = 0; iter < 5; ++iter)
        {
            state = conv.refresh(state, mat);
            double newE = conv.energy(state, mat);
            CHECK(newE <= prevE);
            prevE = newE;
        }
    }

    SUBCASE("Case 3:  negative 2x2")
    {
        std::vector<std::vector<double>> mat = {
            {0, -2},
            {-2, 0}};

        std::vector<int> state = {-1, 1};
        double prevE = conv.energy(state, mat);

        for (int iter = 0; iter < 5; ++iter)
        {
            state = conv.refresh(state, mat);
            double newE = conv.energy(state, mat);
            CHECK(newE <= prevE);
            prevE = newE;
        }
    }

    SUBCASE("Case 4:  4x4")
    {
        std::vector<std::vector<double>> mat = {
            {0, 1, 0, -1},
            {1, 0, -1, 0},
            {0, -1, 0, 1},
            {-1, 0, 1, 0}};

        std::vector<int> state = {1, 1, -1, -1};
        double prevE = conv.energy(state, mat);

        for (int iter = 0; iter < 5; ++iter)
        {
            state = conv.refresh(state, mat);
            double newE = conv.energy(state, mat);
            CHECK(newE <= prevE);
            prevE = newE;
        }
    }
}
