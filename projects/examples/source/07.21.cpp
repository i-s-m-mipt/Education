////////////////////////////////////////////////////////////////////////////////////////////

// chapter : Debugging and Profiling Tools

////////////////////////////////////////////////////////////////////////////////////////////

// content : Testing
//
// content : Library Boost.Test
//
// content : Distribution std::uniform_real_distribution
//
// content : Engine std::default_random_engine

////////////////////////////////////////////////////////////////////////////////////////////

#include <algorithm>
#include <iterator>
#include <print>
#include <random>
#include <type_traits>
#include <utility>
#include <vector>

////////////////////////////////////////////////////////////////////////////////////////////

#define BOOST_TEST_MODULE master

////////////////////////////////////////////////////////////////////////////////////////////

#include <boost/test/data/test_case.hpp>
#include <boost/test/unit_test.hpp>

////////////////////////////////////////////////////////////////////////////////////////////

BOOST_AUTO_TEST_CASE(Test_v1)
{
    std::print("Test_v1\n"); BOOST_TEST(std::max(1, 2) == 1);

    std::print("Test_v1\n"); BOOST_TEST(std::max(1, 2) == 2);
}

////////////////////////////////////////////////////////////////////////////////////////////

BOOST_DATA_TEST_CASE
(
    Test_v2,

    boost::unit_test::data::xrange(1, 3) *

    boost::unit_test::data::xrange(1, 3),

    x, y
)
{
    std::print("Test_v2 : x = {} y = {}\n", x, y);

    BOOST_TEST(x > 0); BOOST_TEST(x < 3);

    BOOST_TEST(y > 0); BOOST_TEST(y < 3);
}

////////////////////////////////////////////////////////////////////////////////////////////

BOOST_DATA_TEST_CASE
(
    Test_v3,

    boost::unit_test::data::xrange(1, 6) ^

    boost::unit_test::data::random
    (
        (
            boost::unit_test::data::distribution = std::uniform_real_distribution(0.0, 1.0),

            boost::unit_test::data::seed = 1,

            boost::unit_test::data::engine = std::default_random_engine()
        )
    ),

    x, y
)
{
    std::print("Test_v3 : x = {} y = {:.3f}\n", x, y);

    BOOST_TEST(y > 0.5);
}

////////////////////////////////////////////////////////////////////////////////////////////

class Dataset
{
public :

    class iterator
    {
    public :

        auto & operator++() &
        {
            m_x += m_y;

            std::swap(m_x, m_y);

            return *this;
        }

    //  -----------------------------------------------------------

        auto operator*() const
        {
            return m_y;
        }

    private :

        int m_x = 1, m_y = 1;
    };

//  ---------------------------------------------------------------

    auto begin() const
    {
        return iterator();
    }

//  ---------------------------------------------------------------

    auto size() const
    {
        return boost::unit_test::data::BOOST_TEST_DS_INFINITE_SIZE;
    }

//  ---------------------------------------------------------------

    static inline auto const arity = 1;
};

////////////////////////////////////////////////////////////////////////////////////////////

namespace boost::unit_test::data::monomorphic
{
    template <> class is_dataset < Dataset > : public std::true_type {};
}

////////////////////////////////////////////////////////////////////////////////////////////

BOOST_DATA_TEST_CASE
(
    Test_v4,

    Dataset() ^ boost::unit_test::data::make({ 1, 2, 3, 5, 8 }),

    x, y
)
{
    BOOST_TEST(x == y);
}

////////////////////////////////////////////////////////////////////////////////////////////

class Fixture
{
public :

    Fixture() : vector(5, 1) {}

//  ------------------------------------------

   ~Fixture()
    {
        vector.clear();
    }

//  ------------------------------------------

    void test(std::size_t size) const
    {
        BOOST_TEST(std::size(vector) == size);
    }

//  ------------------------------------------

    std::vector < int > vector;
};

////////////////////////////////////////////////////////////////////////////////////////////

BOOST_FIXTURE_TEST_CASE(Test_v5, Fixture)
{
    vector.push_back(1); test(6);

    vector.push_back(1); test(7);
}

////////////////////////////////////////////////////////////////////////////////////////////