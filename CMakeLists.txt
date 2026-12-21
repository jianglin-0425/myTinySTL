cmake_minimum_required(VERSION 2.8)
project(MyTinySTL)

set(CMAKE_CXX_STANDARD 11)



add_executable(MyTinySTL main.cpp
        MyTinySTL/type_traits.h
        MyTinySTL/util.h
        algo.h
        MyTinySTL/basic_string.h
        MyTinySTL/iterator.h
        MyTinySTL/alloc.h
        MyTinySTL/allocator.h
        MyTinySTL/construct.h
        MyTinySTL/algobase.h
        MyTinySTL/uninitialized.h
        MyTinySTL/memory.h
        MyTinySTL/exceptdef.h
        MyTinySTL/vector.h
        MyTinySTL/functional.h
        MyTinySTL/heap_algo.h
        MyTinySTL/algo.h
        MyTinySTL/basic_string.h
        MyTinySTL/astring.h
        MyTinySTL/list.h
        MyTinySTL/deque.h
        MyTinySTL/queue.h
        MyTinySTL/stack.h
        MyTinySTL/rb_tree.h
        MyTinySTL/algo_rb_tree.h
        MyTinySTL/hashtable.h
        MyTinySTL/map.h
        MyTinySTL/unordered_map.h
        MyTinySTL/set.h
        MyTinySTL/unordered_set.h
)


add_executable(test_00 test/test00.cpp)
add_executable(test_01_traits test/test_01_traits.cpp)
add_executable(test_02_move test/test_02_move.cpp)

add_executable(test_03_forward test/test_03_forward.cpp)
add_executable(test_04_swap test/test_04_swap.cpp)

add_executable(test_05_new test/test_05_new.cpp)
add_executable(test_06_iterator test/test_06_iterator.cpp)

add_executable(test_07_memory test/test_07_memory.cpp)
add_executable(test_08_functional test/test_08_functional.cpp)

add_executable(test_09_heap test/test_09_heap.cpp)


add_executable(STLTest_01_vector test/stl_test/test_01_vector.cpp
        test/stl_test/test.h)

add_executable(STLTest_02_string test/stl_test/test_02_string.cpp
        test/stl_test/test.h)


add_executable(STLTest_03_list test/stl_test/test_03_list.cpp
        test/stl_test/test.h)

add_executable(STLTest_04_deque test/stl_test/test_04_deque.cpp
        test/stl_test/test.h)

add_executable(STLTest_05_queue test/stl_test/test_05_queue.cpp
        test/stl_test/test.h)

add_executable(STLTest_05_priority_queue test/stl_test/test_05_priority_queue.cpp
        test/stl_test/test.h)
add_executable(STLTest_06_stack test/stl_test/test_06_stack.cpp
        test/stl_test/test.h)

add_executable(STLTest_07_map test/stl_test/test_07_map.cpp
        test/stl_test/test.h)

add_executable(STLTest_08_multimap test/stl_test/test_08_multimap.cpp
        test/stl_test/test.h)

add_executable(STLTest_09_unordered_map test/stl_test/test_09_unordered_map.cpp
        test/stl_test/test.h)

add_executable(STLTest_10_unordered_multimap test/stl_test/test_10_unordered_multimap.cpp
        test/stl_test/test.h)


add_executable(STLTest_11_set test/stl_test/test_11_set.cpp
        test/stl_test/test.h)

add_executable(STLTest_12_multiset test/stl_test/test_12_multiset.cpp
        test/stl_test/test.h)


add_executable(STLTest_13_unordered_set test/stl_test/test_13_unordered_set.cpp
        test/stl_test/test.h)

add_executable(STLTest_14_unordered_multiset test/stl_test/test_14_unordered_multiset.cpp
        test/stl_test/test.h)