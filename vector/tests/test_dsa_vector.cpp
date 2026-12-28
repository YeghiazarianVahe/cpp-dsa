#include "dsa_vector.hpp"

#include <catch2/catch_test_macros.hpp>

#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <utility>
#include <string>

namespace {

using IntVector = dsa::Vector<int>;

IntVector make_vector(std::initializer_list<int> values) {
    IntVector v;
    for (int value : values) {
        v.push_back(value);
    }
    return v;
}

}  // namespace

TEST_CASE("new vector is empty", "[vector][capacity]") {
    IntVector v;
    REQUIRE(v.size() == 0);
    REQUIRE(v.capacity() == 0);
    REQUIRE(v.empty());
}

TEST_CASE("push_back keeps values in order", "[vector][modifiers]") {
    IntVector v;
    v.push_back(10);
    v.push_back(20);
    v.push_back(30);
    REQUIRE(v.size() == 3);
    REQUIRE(v[0] == 10);
    REQUIRE(v[1] == 20);
    REQUIRE(v[2] == 30);
}

TEST_CASE("capacity doubles when full", "[vector][capacity]") {
    IntVector v;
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

TEST_CASE("values survive many reallocations", "[vector][modifiers]") {
    IntVector v;
    for (int i = 0; i < 1000; ++i) {
        v.push_back(i);
    }
    for (int i = 0; i < 1000; ++i) {
        REQUIRE(v[static_cast<std::size_t>(i)] == i);
    }
}

TEST_CASE("at returns the element at a valid index", "[vector][access]") {
    IntVector v = make_vector({10, 20});
    REQUIRE(v.at(0) == 10);
    REQUIRE(v.at(1) == 20);
}

TEST_CASE("at throws out_of_range for an invalid index", "[vector][access]") {
    IntVector v = make_vector({10, 20});
    REQUIRE_THROWS_AS(v.at(2), std::out_of_range);
}

TEST_CASE("const vector allows read access", "[vector][access]") {
    const IntVector v = make_vector({10, 20});
    REQUIRE(v[0] == 10);
    REQUIRE(v.at(1) == 20);
    REQUIRE_THROWS_AS(v.at(2), std::out_of_range);
}

TEST_CASE("clear removes elements but keeps capacity", "[vector][modifiers]") {
    IntVector v = make_vector({10, 20, 30});
    v.clear();
    REQUIRE(v.size() == 0);
    REQUIRE(v.empty());
    REQUIRE(v.capacity() == 4);
    v.push_back(99);
    REQUIRE(v[0] == 99);
    REQUIRE(v.size() == 1);
}

TEST_CASE("pop_back removes the last element", "[vector][modifiers]") {
    IntVector v = make_vector({10, 20, 30});
    v.pop_back();
    REQUIRE(v.size() == 2);
    REQUIRE(v[1] == 20);
    REQUIRE(v.capacity() == 4);
}

TEST_CASE("pop_back throws on an empty vector", "[vector][modifiers]") {
    IntVector v;
    REQUIRE_THROWS_AS(v.pop_back(), std::out_of_range);
}

TEST_CASE("copy has the same elements", "[vector][copy]") {
    IntVector a = make_vector({10, 20, 30});
    IntVector b = a;
    REQUIRE(b.size() == 3);
    REQUIRE(b[0] == 10);
    REQUIRE(b[1] == 20);
    REQUIRE(b[2] == 30);
}

TEST_CASE("copy is independent of the original", "[vector][copy]") {
    IntVector a = make_vector({10});
    IntVector b = a;
    b[0] = 99;
    REQUIRE(a[0] == 10);
    REQUIRE(b[0] == 99);
}

TEST_CASE("copy can grow after copying", "[vector][copy]") {
    IntVector a = make_vector({10, 20, 30});
    IntVector b = a;
    b.push_back(40);
    REQUIRE(b.size() == 4);
    REQUIRE(b[3] == 40);
    REQUIRE(a.size() == 3);
}

TEST_CASE("copy of an empty vector is empty", "[vector][copy]") {
    IntVector a;
    IntVector b = a;
    REQUIRE(b.empty());
    b.push_back(5);
    REQUIRE(b.size() == 1);
    REQUIRE(b[0] == 5);
    REQUIRE(a.empty());
}

TEST_CASE("assignment copies elements and stays independent", "[vector][copy]") {
    IntVector a = make_vector({10, 20});
    IntVector b = make_vector({1});
    b = a;
    REQUIRE(b.size() == 2);
    REQUIRE(b[0] == 10);
    REQUIRE(b[1] == 20);
    b[0] = 99;
    REQUIRE(a[0] == 10);
}

TEST_CASE("target can grow after assignment", "[vector][copy]") {
    IntVector a = make_vector({10, 20, 30});
    IntVector b;
    b = a;
    b.push_back(40);
    REQUIRE(b.size() == 4);
    REQUIRE(b[3] == 40);
    REQUIRE(a.size() == 3);
}

TEST_CASE("self-assignment keeps the vector unchanged", "[vector][copy]") {
    IntVector a = make_vector({1, 2, 3});
    a = a;
    REQUIRE(a.size() == 3);
    REQUIRE(a[0] == 1);
    REQUIRE(a[1] == 2);
    REQUIRE(a[2] == 3);
}

TEST_CASE("assignment can be chained", "[vector][copy]") {
    IntVector a = make_vector({1, 2});
    IntVector b;
    IntVector c;
    c = b = a;
    REQUIRE(b.size() == 2);
    REQUIRE(c.size() == 2);
    for (std::size_t i = 0; i < a.size(); ++i) {
        REQUIRE(b[i] == a[i]);
        REQUIRE(c[i] == a[i]);
    }
}

TEST_CASE("assigning an empty vector clears the target", "[vector][copy]") {
    IntVector a;
    IntVector b = make_vector({1, 2});
    b = a;
    REQUIRE(b.empty());
    b.push_back(5);
    REQUIRE(b.size() == 1);
    REQUIRE(b[0] == 5);
}

TEST_CASE("move does not copy the array", "[vector][move]") {
    IntVector a = make_vector({10});
    const int* p = &a[0];
    IntVector b = std::move(a);
    REQUIRE(&b[0] == p);
}

TEST_CASE("move transfers the elements", "[vector][move]") {
    IntVector a = make_vector({10, 20, 30});
    IntVector b = std::move(a);
    REQUIRE(b.size() == 3);
    REQUIRE(b.capacity() == 4);
    REQUIRE(b[0] == 10);
    REQUIRE(b[1] == 20);
    REQUIRE(b[2] == 30);
    REQUIRE(a.empty());
    REQUIRE(a.capacity() == 0);
}

TEST_CASE("moved-from vector can be reused", "[vector][move]") {
    IntVector a = make_vector({10});
    IntVector b = std::move(a);
    a.push_back(5);
    REQUIRE(a.size() == 1);
    REQUIRE(a[0] == 5);
    REQUIRE(b.size() == 1);
    REQUIRE(b[0] == 10);
}

TEST_CASE("move assignment transfers the elements", "[vector][move]") {
    IntVector a = make_vector({10, 20, 30});
    IntVector b = make_vector({1});
    b = std::move(a);
    REQUIRE(b.size() == 3);
    REQUIRE(b.capacity() == 4);
    REQUIRE(b[0] == 10);
    REQUIRE(b[1] == 20);
    REQUIRE(b[2] == 30);
    REQUIRE(a.empty());
    REQUIRE(a.capacity() == 0);
}

TEST_CASE("move assignment does not copy the array", "[vector][move]") {
    IntVector a = make_vector({10});
    const int* p = &a[0];
    IntVector b;
    b = std::move(a);
    REQUIRE(&b[0] == p);
}

TEST_CASE("self-move keeps the vector unchanged", "[vector][move]") {
    IntVector a = make_vector({10, 20});
    IntVector& same = a;
    a = std::move(same);
    REQUIRE(a.size() == 2);
    REQUIRE(a[0] == 10);
    REQUIRE(a[1] == 20);
}

TEST_CASE("moved-from vector can be reused after move assignment", "[vector][move]") {
    IntVector a = make_vector({10});
    IntVector b;
    b = std::move(a);
    a.push_back(5);
    REQUIRE(a.size() == 1);
    REQUIRE(a[0] == 5);
    REQUIRE(b.size() == 1);
    REQUIRE(b[0] == 10);
}

TEST_CASE("push_back moves an rvalue", "[vector][move]") {
    std::string s = "a long string that does not fit into the small buffer";
    const char* p = s.data();
    dsa::Vector<std::string> v;
    v.push_back(std::move(s));
    REQUIRE(v[0].data() == p);
}

TEST_CASE("push_back of its own element on a full vector keeps both values",
          "[vector][modifiers]") {
    dsa::Vector<std::string> v;
    std::string expected = "a long string that does not fit into the small buffer";
    v.push_back(expected);
    REQUIRE(v.size() == v.capacity());
    v.push_back(v[0]);
    REQUIRE(v.size() == 2);
    REQUIRE(v[0] == expected);
    REQUIRE(v[1] == expected);
}

TEST_CASE("push_back of a moved own element on a full vector keeps its value", "[vector][move]") {
    dsa::Vector<std::string> v;
    std::string expected = "a long string that does not fit into the small buffer";
    v.push_back(expected);
    REQUIRE(v.size() == v.capacity());
    v.push_back(std::move(v[0]));
    REQUIRE(v.size() == 2);
    REQUIRE(v[1] == expected);
}

TEST_CASE("growth moves existing elements instead of copying them", "[vector][modifiers]") {
    dsa::Vector<std::string> v;
    std::string s = "a long string that does not fit into the small buffer";
    const char* p = s.data();
    v.push_back(std::move(s));
    REQUIRE(v[0].data() == p);
    REQUIRE(v.size() == v.capacity());
    v.push_back("another long string that does not fit into the small buffer");
    REQUIRE(v[0].data() == p);
}


TEST_CASE("reserve increases capacity without changing size", "[vector][capacity]") {
    dsa::Vector<int> v;
    v.push_back(10);
    v.push_back(20);
    v.reserve(10);
    REQUIRE(v.size() == 2);
    REQUIRE(v.capacity() == 10);
    REQUIRE(v[0] == 10);
    REQUIRE(v[1] == 20);
}

TEST_CASE("reserve does not decrease capacity", "[vector][capacity]") {
    dsa::Vector<int> v;
    v.reserve(5);
    REQUIRE(v.capacity() == 5);
    v.reserve(3);
    REQUIRE(v.capacity() == 5);
}
