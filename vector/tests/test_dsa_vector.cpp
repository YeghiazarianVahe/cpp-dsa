#include <catch2/catch_test_macros.hpp>
#include "dsa_vector.hpp"
#include <stdexcept>

TEST_CASE("new vector is empty") {
    dsa::Vector v;
    REQUIRE(v.size() == 0);
    REQUIRE(v.capacity() == 0);
    REQUIRE(v.empty() == true);
}

TEST_CASE("push_back keeps values in order") {
    dsa::Vector v;
    v.push_back(10);
    v.push_back(20);
    v.push_back(30);
    REQUIRE(v.size() == 3);
    REQUIRE(v[0] == 10);
    REQUIRE(v[1] == 20);
    REQUIRE(v[2] == 30);
}

TEST_CASE("capacity doubles when full") {
    dsa::Vector v;
    v.push_back(1);
    REQUIRE(v.capacity() == 1);
    v.push_back(2);
    REQUIRE(v.capacity() == 2);
    v.push_back(3);
    REQUIRE(v.capacity() == 4);
    v.push_back(2);
    REQUIRE(v.capacity() == 4);
    v.push_back(2);
    REQUIRE(v.capacity() == 8);
}

TEST_CASE("values survive many reallocations") {
    dsa::Vector v;
    for (int i = 0; i < 1000; ++i) {
        v.push_back(i);
    }
    for (int i = 0; i < 1000; ++i) {
        REQUIRE(v[i] == i);
    }
}

TEST_CASE("at returns the element at a valid index") {
    dsa::Vector v;
    v.push_back(10);
    v.push_back(20);
    REQUIRE(v.at(0) == 10);
    REQUIRE(v.at(1) == 20);
}

TEST_CASE("at throws out_of_range for an invalid index") {
    dsa::Vector v;
    v.push_back(10);
    v.push_back(20);
    REQUIRE_THROWS_AS(v.at(2), std::out_of_range);
}

TEST_CASE("clear removes elements but keeps capacity") {
    dsa::Vector v;
    v.push_back(10);
    v.push_back(20);
    v.push_back(30);
    v.clear();
    REQUIRE(v.size() == 0);
    REQUIRE(v.empty() == true);
    REQUIRE(v.capacity() == 4);
    v.push_back(99);
    REQUIRE(v[0] == 99);
    REQUIRE(v.size() == 1);
}

TEST_CASE("pop_back removes the last element") {
    dsa::Vector v;
    v.push_back(10);
    v.push_back(20);
    v.push_back(30);
    v.pop_back();
    REQUIRE(v.size() == 2);
    REQUIRE(v[1] == 20);
    REQUIRE(v.capacity() == 4);
}

TEST_CASE("pop_back throws on an empty vector") {
    dsa::Vector v;
    REQUIRE_THROWS_AS(v.pop_back(), std::out_of_range);
}

TEST_CASE("copy is independent of the original") {
    dsa::Vector a;
    a.push_back(10);
    dsa::Vector b = a;
    b[0] = 99;
    REQUIRE(a[0] == 10);
}
