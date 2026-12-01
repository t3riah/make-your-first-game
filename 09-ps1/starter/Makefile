# The name of the binary to be created.
TARGET = first-game

# The type of the binary to be created - ps-exe is most common.
TYPE = ps-exe

# The list of source files to compile within the binary.
SRCS = \
	main.cpp \

# Setting the minimum version of the C++. C++-20 is the minimum required version by PSYQo.
CXXFLAGS = -std=c++20

# This will activate the PSYQo library and the rest of the toolchain.
# The nugget repository must be present at third_party/nugget,
# added as a submodule (see README.md). It is NOT vendored here.
include third_party/nugget/psyqo/psyqo.mk
