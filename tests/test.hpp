#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "tc/misc/macros.hpp"

#define TCT_REGISTER(function) namespace { Tc::Test::TestRegistrator TestRegistrator_ ## function (Tc::Test::TestInfo { #function, &function }); }
#define TCT_ASSERT(condition) if (!(condition)) { throw std::exception("Line " STRINGIFY(__LINE__) ": '" #condition "'"); }

namespace Tc::Test
{
    typedef void (*TestMethodPtr)();

    struct TestInfo
    {
        std::string Name;
        TestMethodPtr Method;
    };

    inline std::vector<TestInfo> Tests;

    struct TestRegistrator
    {
        TestRegistrator(TestInfo info)
        {
            Tests.push_back(info);
        }
    };
}
