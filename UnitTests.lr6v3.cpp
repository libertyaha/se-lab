#include "pch.h"
#include "CppUnitTest.h"
#include "..\lr6v3\lab.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace SELabTests {
    const int V = 3; // варіант 3

    TEST_CLASS(CalculateTests) {
public:
    TEST_METHOD(calculate_V3_xMinus1_n5_returns12) {
        // j = 2..3 -> (2+1)*(3+1) = 12
        Assert::AreEqual(12.0, calculate(V, -1.0, 5), 1e-9);
    }
    TEST_METHOD(calculate_V3_xMinus2_n4_returns3) {
        // j = 2..2 -> 3
        Assert::AreEqual(3.0, calculate(V, -2.0, 4), 1e-9);
    }
    TEST_METHOD(calculate_V3_xMinus1_n3_returns1) {
        // порожній добуток дорівнює 1
        Assert::AreEqual(1.0, calculate(V, -1.0, 3), 1e-9);
    }
    TEST_METHOD(calculate_V3_x0_n2_returns2) {
        // i=0 -> 0*1 = 0; i=1 -> 1*2 = 2; сума = 2
        Assert::AreEqual(2.0, calculate(V, 0.0, 2), 1e-9);
    }
    TEST_METHOD(calculate_V3_x1_n3_returns130) {
        // 10 + 36 + 84 = 130
        Assert::AreEqual(130.0, calculate(V, 1.0, 3), 1e-9);
    }
    TEST_METHOD(calculate_V3_x1_n3_notEqual131) {
        Assert::AreNotEqual(131.0, calculate(V, 1.0, 3));
    }
    TEST_METHOD(calculate_V3_x1_n0_throwsInvalidArgument) {
        Assert::ExpectException<std::invalid_argument>([] { calculate(V, 1.0, 0); });
    }
    TEST_METHOD(calculate_V3_x1e6_n100_throwsOverflow) {
        Assert::ExpectException<std::overflow_error>([] { calculate(V, 1e6, 100); });
    }
    };

    TEST_CLASS(CheckValidParamsTests) {
public:
    TEST_METHOD(checkValidParams_V3_n1_noException) {
        try { checkValidParams(3, 1); Assert::IsTrue(true); }
        catch (...) { Assert::Fail(L"No exception was expected"); }
    }
    TEST_METHOD(checkValidParams_V3_n0_throwsInvalidArgument) {
        Assert::ExpectException<std::invalid_argument>([] { checkValidParams(3, 0); });
    }
    TEST_METHOD(checkValidParams_V3_n101_throwsInvalidArgument) {
        Assert::ExpectException<std::invalid_argument>([] { checkValidParams(3, 101); });
    }
    TEST_METHOD(checkValidParams_V13_n5_throwsInvalidArgument) {
        Assert::ExpectException<std::invalid_argument>([] { checkValidParams(13, 5); });
    }
    };

    TEST_CLASS(CheckValidInputTests) {
public:
    TEST_METHOD(checkValidInput_double_2point5_returns2point5) {
        Assert::AreEqual(2.5, checkValidInput<double>("2.5"), 1e-9);
    }
    TEST_METHOD(checkValidInput_int_7_returns7) {
        Assert::AreEqual(7, checkValidInput<int>("7"));
    }
    TEST_METHOD(checkValidInput_double_abc_throwsInvalidArgument) {
        Assert::ExpectException<std::invalid_argument>([] { checkValidInput<double>("abc"); });
    }
    TEST_METHOD(checkValidInput_int_2point5_throwsInvalidArgument) {
        Assert::ExpectException<std::invalid_argument>([] { checkValidInput<int>("2.5"); });
    }
    };

    TEST_CLASS(HelperTests) {
public:
    TEST_METHOD(divide_6_by_3_returns2) {
        Assert::AreEqual(2.0, divide(6.0, 3.0), 1e-9);
    }
    TEST_METHOD(divide_1_by_0_throwsDomainError) {
        Assert::ExpectException<std::domain_error>([] { divide(1.0, 0.0); });
    }
    TEST_METHOD(sum_1to4_identity_returns10) {
        Assert::AreEqual(10.0, sum(1, 4, [](int i) { return 1.0 * i; }), 1e-9);
    }
    TEST_METHOD(product_1to4_identity_returns24) {
        Assert::AreEqual(24.0, product(1, 4, [](int i) { return 1.0 * i; }), 1e-9);
    }
    TEST_METHOD(product_emptyRange_returns1) {
        Assert::AreEqual(1.0, product(3, 2, [](int i) { return 1.0 * i; }), 1e-9);
    }
    };
}
