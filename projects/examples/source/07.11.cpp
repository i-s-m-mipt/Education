/////////////////////////////////////////////////////////////////////

// chapter : Debugging and Profiling Tools

/////////////////////////////////////////////////////////////////////

// content : Exception Safety Guarantees
//
// content : Exceptions in Constructors and Destructors
//
// content : Function Try Blocks
//
// content : Exception std::runtime_error
//
// content : Non-Throwing Functions
//
// content : Function Specifier noexcept
//
// content : Operator noexcept
//
// content : Function std::empty

/////////////////////////////////////////////////////////////////////

#include <cassert>
#include <exception>
#include <iostream>
#include <print>
#include <stdexcept>
#include <type_traits>
#include <vector>

/////////////////////////////////////////////////////////////////////

class Entity
{
public :

    Entity(int x) try : m_x(x)
    {
        if (m_x < 0)
        {
            throw std::runtime_error("error");
        }
    }
    catch (std::exception const & exception)
    {
        std::cerr << "Entity::Entity : " << exception.what() << '\n';

        throw;
    }

//  -----------------------------------------------------------------

   ~Entity() noexcept
    {
        try
        {
            std::print("Entity::~Entity\n");
        }
        catch (...) {}
    }

//  -----------------------------------------------------------------

    auto get() const noexcept
    {
        return m_x;
    }

private :

    int m_x = 0;
};

/////////////////////////////////////////////////////////////////////

void test_v1()
{
    std::print("test_v1\n");
}

/////////////////////////////////////////////////////////////////////

void test_v2() // support : https://compiler-explorer.com
{
    Entity entity_1(1); test_v1();

    Entity entity_2(2); test_v1();
}

/////////////////////////////////////////////////////////////////////

void test_v3() noexcept // support : https://compiler-explorer.com
{
    Entity entity_1(1); test_v1();

    Entity entity_2(2); test_v1();
}

/////////////////////////////////////////////////////////////////////

int main()
{
    Entity entity_1(1);

    Entity entity_2(2);

//  ----------------------------------------------------------

    test_v2();

    test_v3();

//  ----------------------------------------------------------

    static_assert(noexcept(std::declval < Entity > ().get()));

//  ----------------------------------------------------------

    assert(std::empty(std::vector < int > ()));
}

/////////////////////////////////////////////////////////////////////