cmake_minimum_required(VERSION 3.16)

project(hzip C)

set(CMAKE_C_STANDARD 11)

add_executable(
        hzip
        main.c
        file_util.c
        hzip.c
        frequency.c
        pqueue.c
        huffman_tree.c
        key_table.c
        io.c
)

add_executable(pqueue_test pqueue.c pqueue_test.c)
add_executable(htree_test huffman_tree.c htree_test.c pqueue.c key_table.c)
add_executable(io_test io_test.c io.c key_table.c huffman_tree.c)
add_executable(frequency_test frequency.c frequency_test.c)
add_executable(key_table_test key_table.c key_table_test.c)
add_executable(file_util_test file_util.c file_util_test.c)
add_executable(compress_test hzip.c frequency.c pqueue.c huffman_tree.c key_table.c io.c compress_test.c)
add_executable(hunzip hunzip.c file_util.c hzip.c frequency.c pqueue.c huffman_tree.c key_table.c io.c)

enable_testing()

add_test(usage_test hzip)
set_tests_properties(usage_test PROPERTIES WILL_FAIL TRUE)

add_test(pqueue_test pqueue_test)
set_tests_properties(pqueue_test PROPERTIES WILL_FAIL FALSE)

add_test(htree_test htree_test)
set_tests_properties(htree_test PROPERTIES WILL_FAIL FALSE)

add_test(io_test io_test)
set_tests_properties(io_test PROPERTIES WILL_FAIL FALSE)

add_test(frequency_test frequency_test)
set_tests_properties(frequency_test PROPERTIES WILL_FAIL FALSE)

add_test(key_table_test key_table_test)
set_tests_properties(key_table_test PROPERTIES WILL_FAIL FALSE)

add_test(file_util_test file_util_test)
set_tests_properties(file_util_test PROPERTIES WILL_FAIL FALSE)

add_test(compress_test compress_test)
set_tests_properties(compress_test PROPERTIES WILL_FAIL FALSE)

install(TARGETS hzip DESTINATION bin)
