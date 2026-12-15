cmake_minimum_required(VERSION 3.31)
project(LeetCode)

set(CMAKE_CXX_STANDARD 20)

add_executable(LeetCode
        Longest_Palindrome_Substring.cpp
        Median_of_Two_Sorted_Arrays.cpp
        Longest_Substring_Without_Repeating_Char.cpp
        "Zigzag Conversion.cpp"
        "Reverse Integer.cpp"
        string_to_int.cpp
        palindrome_num.cpp
        Integer_to_Roman.cpp
        threesome.cpp
)
