g++ main.cpp \
  -I../spine-c/spine-c/include \
  ../spine-c/spine-c/src/spine/*.c \
  -o main



g++ main.cpp \
spine_extension.c \
-I../spine-c/spine-c/include \
../spine-c/spine-c/src/spine/*.c \
-o main && ./main