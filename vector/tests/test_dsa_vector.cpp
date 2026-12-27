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

TEST_CASE("assignment copies elements and stays independent") {
    dsa::Vector a;
    a.push_back(10);
    a.push_back(20);
    dsa::Vector b;
    b.push_back(1);
    b = a;
    REQUIRE(b.size() == a.size())
    for (std::size_t i = 0; i < a.size(); ++i) {
        REQUIRE(a[i] == b[i]);
    }
    b[0] = 99;
    REQUIRE(a[0] == 10);
}

TEST_CASE("target can grow after assignment") {
    dsa::Vector a;
    dsa::Vector b;
    a.push_back(10);
    a.push_back(20);
    a.push_back(30);
    b = a;
    b.push_back(40);
    REQUIRE(b.size() == 4);
    REQUIRE(b[3] == 40);
    REQUIRE(a.size() == 3);
}

TEST_CASE("self-assignment keeps the vector unchanged") {
    dsa::Vector a;
    a.push_back(1);
    a.push_back(2);
    a.push_back(3);
    a = a;
    REQUIRE(a[0] == 1);
    REQUIRE(a[1] == 2);
    REQUIRE(a[2] == 3);
}

TEST_CASE("assignment can be chained") {
    dsa::Vector a;
    a.push_back(1);
    a.push_back(2);
    a.push_back(3);
    dsa::Vector b;
    dsa::Vector c;
    c = b = a;
    for (std::size_t i = 0; i < a.size(); ++i) {
        REQUIRE(b[i] == a[i]);
        REQUIRE(c[i] == a[i]);
    }
}

