# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "C:/Users/lolmi/CLionProjects/Auto-Correct-ish(Heapsort)/cmake-build-debug/_deps/malena-src"
  "C:/Users/lolmi/CLionProjects/Auto-Correct-ish(Heapsort)/cmake-build-debug/_deps/malena-build"
  "C:/Users/lolmi/CLionProjects/Auto-Correct-ish(Heapsort)/cmake-build-debug/_deps/malena-subbuild/malena-populate-prefix"
  "C:/Users/lolmi/CLionProjects/Auto-Correct-ish(Heapsort)/cmake-build-debug/_deps/malena-subbuild/malena-populate-prefix/tmp"
  "C:/Users/lolmi/CLionProjects/Auto-Correct-ish(Heapsort)/cmake-build-debug/_deps/malena-subbuild/malena-populate-prefix/src/malena-populate-stamp"
  "C:/Users/lolmi/CLionProjects/Auto-Correct-ish(Heapsort)/cmake-build-debug/_deps/malena-subbuild/malena-populate-prefix/src"
  "C:/Users/lolmi/CLionProjects/Auto-Correct-ish(Heapsort)/cmake-build-debug/_deps/malena-subbuild/malena-populate-prefix/src/malena-populate-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "C:/Users/lolmi/CLionProjects/Auto-Correct-ish(Heapsort)/cmake-build-debug/_deps/malena-subbuild/malena-populate-prefix/src/malena-populate-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "C:/Users/lolmi/CLionProjects/Auto-Correct-ish(Heapsort)/cmake-build-debug/_deps/malena-subbuild/malena-populate-prefix/src/malena-populate-stamp${cfgdir}") # cfgdir has leading slash
endif()
