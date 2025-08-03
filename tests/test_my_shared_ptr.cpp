#include <cassert>
#include <iostream>
#include <string>
#include "my_shared_ptr.hpp"  // We'll make this later as the header-only version

void test_basic_construction() {
    MySharedPtr<int> p(new int(42));
    assert(*p == 42);
    assert(p.use_count() == 1);
}

void test_copy_semantics() {
    MySharedPtr<std::string> p1(new std::string("hello"));
    MySharedPtr<std::string> p2 = p1;
    assert(p1.use_count() == 2);
    assert(p2.use_count() == 2);
    assert(*p1 == "hello");
}

void test_move_semantics() {
    MySharedPtr<int> p1(new int(10));
    MySharedPtr<int> p2 = std::move(p1);
    assert(p1.get() == nullptr);
    assert(p2.use_count() == 1);
    assert(*p2 == 10);
}

void test_reset() {
    MySharedPtr<int> p(new int(123));
    p.reset(new int(456));
    assert(*p == 456);
    assert(p.use_count() == 1);
}

void test_destruction() {
    MySharedPtr<int> p(new int(99));
    {
        MySharedPtr<int> p2 = p;
        assert(p.use_count() == 2);
    }
    assert(p.use_count() == 1);
}

void test_custom_deleter() {
    bool deleted = false;
    auto deleter = [&](int* p) {
        deleted = true;
        delete p;
    };

    {
        MySharedPtr<int, decltype(deleter)> p(new int(777), deleter);
        assert(*p == 777);
    }
    assert(deleted);
}

void test_weak_ptr_lifecycle() {
    MySharedPtr<int> sp(new int(42));
    MyWeakPtr<int> wp(sp);
    assert(!wp.expired());
    sp.reset();
    assert(wp.expired());
}

void run_all_tests() {
    test_basic_construction();
    test_copy_semantics();
    test_move_semantics();
    test_reset();
    test_destruction();
    test_custom_deleter();
    test_weak_ptr_lifecycle();

    std::cout << "✅ All tests passed.\n";
}

int main() {
    run_all_tests();
    return 0;
}