cmake_minimum_required(VERSION 4.1)

project(config)

add_subdirectory(struct)
# JSON parsing fills growable containers, which constexpr configs don't have.
if(NOT CONFIG_IS_CONSTEXPR)
    add_subdirectory(json)
endif()
