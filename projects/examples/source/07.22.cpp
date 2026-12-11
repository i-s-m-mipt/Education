/////////////////////////////////////////////////////////////////////////////////

// chapter : Debugging and Profiling Tools

/////////////////////////////////////////////////////////////////////////////////

// content : Testing
//
// content : Library Google.Test
//
// content : Wrapper std::pair
//
// content : Function std::make_pair

/////////////////////////////////////////////////////////////////////////////////

#include <algorithm>
#include <iterator>
#include <print>
#include <random>
#include <tuple>
#include <utility>
#include <vector>

/////////////////////////////////////////////////////////////////////////////////

#include <gtest/gtest.h>

/////////////////////////////////////////////////////////////////////////////////

TEST(Master, Test_v1)
{
    std::print("Test_v1\n"); EXPECT_EQ(std::max(1, 2), 1);

    std::print("Test_v1\n"); EXPECT_EQ(std::max(1, 2), 2);
}

/////////////////////////////////////////////////////////////////////////////////

class Test_v2 : public testing::TestWithParam < std::tuple < int, int > > {};

/////////////////////////////////////////////////////////////////////////////////

TEST_P(Test_v2, Parameters)
{
    auto [x, y] = GetParam();

    std::print("Test_v2 : x = {} y = {}\n", x, y);

    EXPECT_GT(x, 0); EXPECT_LT(x, 3);

    EXPECT_GT(y, 0); EXPECT_LT(y, 3);
}

/////////////////////////////////////////////////////////////////////////////////

INSTANTIATE_TEST_SUITE_P
(
    Master, Test_v2, testing::Combine(testing::Range(1, 3), testing::Range(1, 3))
);

/////////////////////////////////////////////////////////////////////////////////

class Test_v3 : public testing::TestWithParam < std::pair < int, double > > {};

/////////////////////////////////////////////////////////////////////////////////

auto make_pairs_v1()
{
    std::vector < std::pair < int, double > > pairs;

    std::uniform_real_distribution distribution(0.0, 1.0);

    std::default_random_engine engine(1);

    for (auto i = 1; i < 6; ++i)
    {
        pairs.push_back(std::make_pair(i, distribution(engine)));
    }

    return pairs;
}

/////////////////////////////////////////////////////////////////////////////////

TEST_P(Test_v3, Parameters)
{
    auto [x, y] = GetParam();

    std::print("Test_v3 : x = {} y = {:.3f}\n", x, y);

    EXPECT_GT(y, 0.5);
}

/////////////////////////////////////////////////////////////////////////////////

INSTANTIATE_TEST_SUITE_P(Master, Test_v3, testing::ValuesIn(make_pairs_v1()));

/////////////////////////////////////////////////////////////////////////////////

class Dataset
{
public :

    class Iterator
    {
    public :

        auto operator++(int) &
        {
            auto x = *this;

            m_x += m_y;

            std::swap(m_x, m_y);

            return x;
        }

    //  ------------------------

        auto operator*() const
        {
            return m_y;
        }

    private :

        int m_x = 1, m_y = 1;
    };

//  ----------------------------

    auto begin() const
    {
        return Iterator();
    }
};

/////////////////////////////////////////////////////////////////////////////////

class Test_v4 : public testing::TestWithParam < std::pair < int, int > > {};

/////////////////////////////////////////////////////////////////////////////////

auto make_pairs_v2()
{
    std::vector < std::pair < int, int > > pairs;

    Dataset dataset;

    auto iterator = std::begin(dataset);

    for (auto element : { 1, 2, 3, 5, 8 })
    {
        pairs.push_back(std::make_pair(*(iterator++), element));
    }

    return pairs;
}

/////////////////////////////////////////////////////////////////////////////////

TEST_P(Test_v4, Parameters)
{
    auto [x, y] = GetParam();

    EXPECT_EQ(x, y);
}

/////////////////////////////////////////////////////////////////////////////////

INSTANTIATE_TEST_SUITE_P(Master, Test_v4, testing::ValuesIn(make_pairs_v2()));

/////////////////////////////////////////////////////////////////////////////////

class Fixture : public testing::Test
{
public :

    Fixture() : vector(5, 1) {}

//  ---------------------------------------

   ~Fixture()
    {
        vector.clear();
    }

//  ---------------------------------------

    void test(std::size_t size) const
    {
        EXPECT_EQ(std::size(vector), size);
    }

//  ---------------------------------------

    std::vector < int > vector;
};

/////////////////////////////////////////////////////////////////////////////////

TEST_F(Fixture, Test_v5)
{
    vector.push_back(1); test(6);

    vector.push_back(1); test(7);
}

/////////////////////////////////////////////////////////////////////////////////