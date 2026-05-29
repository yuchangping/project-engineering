# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file LICENSE.rst or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION ${CMAKE_VERSION}) # this file comes with cmake

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "D:/辅导/计算机图形学/build_codex_verify/_deps/glfw-src")
  file(MAKE_DIRECTORY "D:/辅导/计算机图形学/build_codex_verify/_deps/glfw-src")
endif()
file(MAKE_DIRECTORY
  "D:/辅导/计算机图形学/build_codex_verify/_deps/glfw-build"
  "D:/辅导/计算机图形学/build_codex_verify/_deps/glfw-subbuild/glfw-populate-prefix"
  "D:/辅导/计算机图形学/build_codex_verify/_deps/glfw-subbuild/glfw-populate-prefix/tmp"
  "D:/辅导/计算机图形学/build_codex_verify/_deps/glfw-subbuild/glfw-populate-prefix/src/glfw-populate-stamp"
  "D:/辅导/计算机图形学/build_codex_verify/_deps/glfw-subbuild/glfw-populate-prefix/src"
  "D:/辅导/计算机图形学/build_codex_verify/_deps/glfw-subbuild/glfw-populate-prefix/src/glfw-populate-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "D:/辅导/计算机图形学/build_codex_verify/_deps/glfw-subbuild/glfw-populate-prefix/src/glfw-populate-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "D:/辅导/计算机图形学/build_codex_verify/_deps/glfw-subbuild/glfw-populate-prefix/src/glfw-populate-stamp${cfgdir}") # cfgdir has leading slash
endif()
