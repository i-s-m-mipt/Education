//////////////////////////////////////////////////////////////

// chapter : Debugging and Profiling Tools

//////////////////////////////////////////////////////////////

// content : Exceptions
//
// content : Zero-Overhead Principle
//
// content : Expression throw
//
// content : User-Defined Exceptions
//
// content : Exception std::exception
//
// content : Attribute [[noreturn]]
//
// content : Dead Code Elimination
//
// content : Stack Unwinding
//
// content : Statements try and catch
//
// content : Stream std::cerr
//
// content : Rethrowing Exceptions
//
// content : Slicing Objects
//
// content : Catch-All Handlers
//
// content : Function std::terminate
//
// content : Function std::current_exception
//
// content : Pointer std::exception_ptr

//////////////////////////////////////////////////////////////

#include <exception>
#include <iostream>
#include <print>
#include <vector>

//////////////////////////////////////////////////////////////

class Exception : public std::exception
{
public :

    Exception(int x) : m_x(x) {}

//  -------------------------------------------

    char const * what() const noexcept override
    {
        return "exception";
    }

private :

    int m_x = 0;
};

//////////////////////////////////////////////////////////////

[[noreturn]] void test_v1()
{
    std::print("test_v1\n");

//  auto x = new auto(1); // error

    std::vector < int > vector = { 1, 2, 3, 4, 5 };

//  throw 1; // bad

    throw Exception(1);

//  delete x; // error

    std::print("test_v1\n");
}

//////////////////////////////////////////////////////////////

[[noreturn]] void test_v2()
{
    std::print("test_v2\n");

    try
    {
        test_v1();
    }
    catch (std::exception const & exception)
    {
        std::cerr << "test_v2 : " << exception.what() << '\n';

    //  throw exception; // bad

        throw;
    }

    std::print("test_v2\n");
}

//////////////////////////////////////////////////////////////

[[noreturn]] void test_v3()
{
    test_v2();
}

//////////////////////////////////////////////////////////////

int main()
{
    try
    {
        test_v3();
    }
    catch (Exception const & exception)
    {
        std::cerr << "main : " << exception.what() << '\n';
    }
    catch (std::exception const & exception)
    {
        std::cerr << "main : " << exception.what() << '\n';
    }
//  catch (Exception const & exception) // error
//  {
//      std::cerr << "main : " << exception.what() << '\n';
//  }
    catch (...)
    {
        std::cerr << "main : unknown exception\n";

    //  ------------------------------------------

        auto exception = std::current_exception();
    }
}

//////////////////////////////////////////////////////////////